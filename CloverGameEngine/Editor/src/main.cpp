#include "CloverEngine.h"
#include "EngineMacros.h"

#include <windows.h> 
#include <filesystem>


#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

//forces program to use dedicated nvidia gpu
extern "C" {
    _declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
}


int main() {


    std::shared_ptr<CloverEngine> Engine = std::make_shared<CloverEngine>();

    std::cout << "Current Working Dir: " << std::filesystem::current_path() << "\n";
    Engine->InitEngine();
    Engine->RunEngine();
    Engine->ExitEngine();
  
    return 0;
}
