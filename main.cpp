#include <iostream>
#include <thread>

#include "discord_api.h"
#include "interface_api.h"
#include "tg_api.h"


int main() {
    std::thread t1(tg_init);
    ds_init();
    return 0;
}
