//
// Created by andrew on 05.03.26.
//

#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <sys/socket.h>
#include <netdb.h>
#include <cstring>
#include <stdexcept>
#include <arpa/inet.h>
#include <iostream>
#include "AbstractClient.h"
#include "AudioHandler.h"
#include "AudioPacket.h"
#include "ClientIdentifier.h"
#include "ServerAuthResponseHeader.h"
#include "ServerConversationHeader.h"
#include "ClientAuthHeader.h"
#include "ClientConversationHeader.h"
#include "ServerStatus.h"
#include "SignalContext.h"
class ConversationClient : public AbstractClient {
public:
    ConversationClient(ServerInfo serverInfo, std::shared_ptr<AudioHandler> audioHandler) : AbstractClient(serverInfo), audioHandler(std::move(audioHandler)) {};
    void sendAudioPacket(const AudioPacket& audioPacket);
    std::tuple<const std::vector<std::int16_t>&,ServerStatus> getResponseFromServer();
    void run() override;
private:
    std::vector<std::int16_t> responseBuffer;
    std::shared_ptr<AudioHandler> audioHandler = nullptr;
    std::size_t sentenceLength = 0;
};
