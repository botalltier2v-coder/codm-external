#include <cstdio>
#include <unistd.h>
#include <cstdlib>
#include <fcntl.h>
#include <dirent.h>
#include <pthread.h>
#include <fstream>
#include <cstring>
#include <ctime>
#include <malloc.h>
#include <iostream>
#include <fstream>
#include <sys/system_properties.h>
#include <ctime>
#include <string>  // Include this header for std::string
#include <iostream>
#include <main.h>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include "external/json.hpp"
#include "Login/Jni_Stuff.h"





int main() {

    std::string key;
    std::ifstream keyFile(oxorany("/storage/emulated/0/Android/data/com.activision.callofduty.shooter/key.txt"));

    bool need_key = true;
    if (keyFile.is_open()) {
        std::getline(keyFile, key);
        keyFile.close();
        std::cout << oxorany("Save Key.\n");

        
        if (check_vpn()) {
            std::cout << oxorany("Please Turn Off VPN.\n");
            return 1;
        }

     
        std::string err = Login(key.c_str());
        if (err == "OK") {
            need_key = false;
        } else {
            std::cout << oxorany("Error: ") << err << "\n";
        }
    }

    if (need_key) {
        std::cout << oxorany("Please Login! (Copy Key to Clipboard)\n");
        std::cout << oxorany("Enter Key: ");
        std::cin >> key;

        std::ofstream outFile(oxorany("/storage/emulated/0/Android/data/key.txt"));
        outFile << key;
        outFile.close();
    }

    
    if (check_vpn()) {
        std::cout << oxorany("Please Turn Off VPN.\n");
        return 1;
    }


    std::string err = Login(key.c_str());

    
    if (err == oxorany("OK")) {
        if (check_vpn()) {
            std::cout << oxorany("Please Turn Off VPN.\n");
            return 1;
        }
        if (bValid && g_Auth == g_Token) {
            if (check_vpn()) {
                std::cout << oxorany("Please Turn Off VPN.\n");
                return 1;
            }
            std::cout << oxorany("Login Success!\n");
            
            screen_config();
                init_screen_x = screen_x + screen_y;
                init_screen_y = screen_y + screen_x;
                if (!init_egl(init_screen_x, init_screen_y)) {
                    exit(0);
                }
                ImGui_init();  
                DrawInit();
                new std::thread(TouchScreenHandle);
                new std::thread(AimBotAuto);

                while (1) {
                    tick();  
                }
                shutdown();
        } else {
            if (check_vpn()) {
                std::cout << oxorany("Please Turn Off VPN.\n");
                return 1;
            }
            if (check_vpn()) {
                std::cout << oxorany("Please Turn Off VPN.\n");
                return 1;
            }
            // Hiển thị thông báo lỗi khi bValid hoặc g_Auth không đúng
            std::cout << oxorany("Lỗi: Đăng nhập không thành công!\n");
        }
    } else if (!err.empty()) {
        if (check_vpn()) {
            std::cout << oxorany("Please Turn Off VPN.\n");
            return 1;
        }
        // Hiển thị thông báo lỗi khi có lỗi không phải "OK"
        std::cout << oxorany("Error: ") << err << "\n";
    }

    return 0;
}
/*
int main() {
   
            screen_config();
                init_screen_x = screen_x + screen_y;
                init_screen_y = screen_y + screen_x;
                if (!init_egl(init_screen_x, init_screen_y)) {
                    exit(0);
                }
                ImGui_init();  
                DrawInit();
                new std::thread(TouchScreenHandle);
                new std::thread(AimBotAuto);

                while (1) {
                    tick();  
                }
                shutdown();
             

    return 0;
}*/
