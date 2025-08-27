//
// Created by V.M Morozov hoprik on 8/28/25.
//

#include "discord_api.h"

#include <cstdio>
#include <cstring>
#include <ctime>
#include <thread>

#include "discord_rpc.h"
#include "interface_api.h"

const char* APPLICATION_ID = "345229890980937739";
static int SendPresence = 1;
int64_t TimeStart;

static void updateDiscordPresence()
{
    if (SendPresence) {
        char buffer[256];
        DiscordRichPresence discordPresence;
        memset(&discordPresence, 0, sizeof(discordPresence));
        std::string spotifyData = spotify();
        if (!spotifyData.empty() && spotifyData.length() < 128) {
            strncpy(buffer, spotifyData.c_str(), sizeof(buffer) - 1);
            buffer[sizeof(buffer) - 1] = '\0';
            discordPresence.state = buffer;
        } else {
            discordPresence.state = "Ничего не слушает";
        }
        discordPresence.startTimestamp = time(0) - wakatime_int() * 3600;
        discordPresence.endTimestamp = time(0) + 5 * 60;
        discordPresence.largeImageKey = "canary-large";
        discordPresence.smallImageKey = "ptb-small";
        Discord_UpdatePresence(&discordPresence);
    }
    else {
        Discord_ClearPresence();
    }
}


void startDiscord() {
    DiscordEventHandlers handlers;
    Discord_Initialize(APPLICATION_ID, &handlers, 1, NULL);
    while (true) {
        updateDiscordPresence();
        sleep(10);
    }
}

void ds_init() {
    startDiscord();
}
