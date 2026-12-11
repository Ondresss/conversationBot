#include <iostream>
#include <memory>
#include <shared_mutex>
#include <spdlog/spdlog.h>
#include <utility>

#ifdef __linux_specific__
#include <cstdlib>
#endif

#include "../headers/AudioHandler.h"
#include "../headers/ConversationBot.h"
#include "../headers/argparse.hpp"
#include "../headers/CameraHandler.h"
#include "../headers/CameraClient.h"
#include "../headers/TelemetryHandler.h"
#include "../headers/TelemetryClient.h"
#include "../modules/lcdRenderer/LcdRenderer.h"
#include "../modules/lcd1in28/Lcd1in28.h"
#include "../headers/DisplayHandler.h"
int main(int argc,const char** argv) {
    #ifdef __linux_specific__
    setenv("PIPEWIRE_RATE", "16000", 0);
    setenv("PULSE_RATE", "16000", 0);
    #endif

    try
    {
        argparse::ArgumentParser program("conversationClient", "1.0");
        program.add_description("Voice assistant client for interactive toy. Captures audio and sends it to the server.");

        program.add_epilog("Examples of usage:\n"
                           "  ./conversationClient -th 0.05 -port 9999\n"
                           "  ./conversationClient --ip 192.168.1.50 -port 8080\n"
                           "  ./conversationClient --ip 192.168.1.50 -port 8080 -sr 16000 -noChannels 1 -eoSentenceTh 45");
        program.add_argument("-th","--th","-noiceThreshold")
       .help("Silence and noice threshold value")
       .default_value(0.02f)
       .scan<'f', float>();
        program.add_argument("-ip","--ip").help("Specify IP address of the server").default_value(std::string("0.0.0.0"));
        program.add_argument("-port","--port").help("Specify port of the server").default_value(9999).scan<'i',int>();
        program.add_argument("-sr","-sampleRate","--sr").help("Specify sample rate for audio").default_value(16000).scan<'i',int>();
        program.add_argument("-noChannels").help("Specify number of channels for audio").default_value(1).scan<'i',int>();
        program.add_argument("-eoSentenceTh").help("specify threshold for end of sentence").default_value(45).scan<'i',int>();
        program.add_argument("-imagePort","--imagePort").help("Specify port for image server").default_value(9998).scan<'i',int>();
        program.add_argument("-imageIp","--imageIp").help("Specify IP address for image server").default_value(std::string("0.0.0.0"));
        program.add_argument("-noFrames","--noFrames").help("Specify number of frames for specific period of x seconds").default_value(2).scan<'i',int>();
        program.add_argument("-noSecondsPeriod","--noSecondsPeriod").help("Specify number of seconds for which will be frames sent").default_value(1).scan<'i',int>();
        program.add_argument("-frameWidth","--frameWidth").help("Specify frame width").default_value(640).scan<'i',int>();
        program.add_argument("-frameHeight","--frameHeight").help("Specify frame height").default_value(480).scan<'i',int>();
        program.add_argument("-audioMenu","--audioMenu").help("Enable interactive audio menu").flag();
        program.add_argument("-sensorMenu","--sensorMenu").help("Enable interactive sensor menu").flag();
        program.add_argument("-sensorIp","--sensorIp").help("Specify IP address for sensor server").default_value(std::string("0.0.0.0"));
        program.add_argument("-sensorPort","--sensorPort").help("Specify port for sensor server").default_value(9997).scan<'i',int>();
        program.parse_args(argc,argv);
        bool audioMenuEnabled = program.is_used("--audioMenu") || program.is_used("-audioMenu");
        bool sensorMenuEnabled = program.is_used("--sensorMenu") || program.is_used("-sensorMenu");
        double noiseThreshold = program.get<float>("-th");
        std::string ip = program.get<std::string>("-ip");
        int port = program.get<int>("-port");
        int sr = program.get<int>("-sr");
        int noChannels = program.get<int>("-noChannels");
        int eoSentenceTh = program.get<int>("-eoSentenceTh");
        int imagePort = program.get<int>("-imagePort");
        std::string imageIp = program.get<std::string>("-imageIp");
        std::string sensorIp = program.get<std::string>("-sensorIp");
        int sensorPort = program.get<int>("-sensorPort");
        CameraHandler::CameraHandlerParams cameraParams{};
        cameraParams.noFramesPerXSec = std::make_pair(program.get<int>("-noFrames"), program.get<int>("-noSecondsPeriod"));
        cameraParams.width = program.get<int>("-frameWidth");
        cameraParams.height = program.get<int>("-frameHeight");
        ConversationBot::initLogging();
        std::shared_ptr<AudioHandler> handler = nullptr;
        std::shared_ptr<TelemetryHandler> telemetryHandler = nullptr;
        if(audioMenuEnabled)  {
            spdlog::info("Audio menu enabled, user will be prompted to select audio device and sample rate");
            handler = std::make_shared<AudioHandler>();
        }
        else {
             handler = std::make_shared<AudioHandler>(noChannels,0,sr,512,noiseThreshold,eoSentenceTh);
        }
        if(sensorMenuEnabled) {
            spdlog::info("Sensor menu enabled, user will be prompted to select sensors");
            telemetryHandler = std::make_shared<TelemetryHandler>();
        }
        else {
            spdlog::error("Sensor menu is not enabled, but sensor server IP and port are provided. Sensor menu must be enabled to use sensor server.");
            throw std::runtime_error("Sensor menu is not enabled, but sensor server IP and port are provided. Sensor menu must be enabled to use sensor server.");    
        }
        DevConfigLgpio devConfig(DisplaySpiConfig{0, 0, 20000000, 0}, DisplayPinConfig{0, 24, 27, 23});
        Lcd1In28 lcd(devConfig);
        std::shared_ptr<std::mutex> mutex = std::make_shared<std::mutex>();
        auto i2cBus = std::make_shared<I2CBus>(1, 0x15,mutex);

        TouchHandlerConfig touchCfg{
            .gpioChip = 0,
            .tpRstPin = 6,
            .tpIntPin = 16,
            .minSwipePx = 35,
            .releaseTimeoutMs = 70,
            .pollIntervalMs = 8,
            .emitTouchMove = false
        };

        auto touchHandler = std::make_shared<TouchHandler>(i2cBus, touchCfg);
        std::shared_ptr<DisplayHandler> displayHandler = std::make_shared<DisplayHandler>(std::make_shared<LcdRenderer>(lcd), touchHandler);
        ServerInfo conversationServerInfo{ip,port};
        std::shared_ptr<AbstractClient> conversationClient = std::make_shared<ConversationClient>(conversationServerInfo, handler);
        std::shared_ptr<AbstractClient> imageClient = std::make_shared<CameraClient>(ServerInfo{imageIp,imagePort},cameraParams);
        std::shared_ptr<AbstractClient> telemetryClient = std::make_shared<TelemetryClient>(ServerInfo{sensorIp,sensorPort},telemetryHandler);
        ConversationBot bot({conversationClient, imageClient, telemetryClient}, displayHandler);
        bot.run();
    } catch (std::exception& e) {
        spdlog::error("Main() -> Exception occured exiting because {}",e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
