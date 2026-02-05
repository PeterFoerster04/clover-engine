#pragma once

#include <iostream>



#define CONSOLE_COLOR_BLACK   "\033[30m"
#define CONSOLE_COLOR_RED     "\033[31m"
#define CONSOLE_COLOR_GREEN   "\033[32m"
#define CONSOLE_COLOR_YELLOW  "\033[33m"
#define CONSOLE_COLOR_BLUE    "\033[34m"
#define CONSOLE_COLOR_MAGENTA "\033[35m"
#define CONSOLE_COLOR_CYAN    "\033[36m"
#define CONSOLE_COLOR_WHITE   "\033[37m"

// Bright variants
#define CONSOLE_COLOR_BRIGHT_BLACK   "\033[90m"
#define CONSOLE_COLOR_BRIGHT_RED     "\033[91m"
#define CONSOLE_COLOR_BRIGHT_GREEN   "\033[92m"
#define CONSOLE_COLOR_BRIGHT_YELLOW  "\033[93m"
#define CONSOLE_COLOR_BRIGHT_BLUE    "\033[94m"
#define CONSOLE_COLOR_BRIGHT_MAGENTA "\033[95m"
#define CONSOLE_COLOR_BRIGHT_CYAN    "\033[96m"
#define CONSOLE_COLOR_BRIGHT_WHITE   "\033[97m"

#define CONSOLE_COLOR_RESET   "\033[0m"

#define CONSOLE_DEFAULT_COLOR CONSOLE_COLOR_WHITE


enum class LogType {
    Log,
    Warning,
    Error,
    Success,
    Call,
};

enum class LogCategory {
    Default,
    Engine,
    Scene,
    Viewport,
    GameElement,
    GameComponent,
    Game,
    Player,
    UI,
    Shader,
    Texture,
    Material,
    Asset,
    Renderer
};


inline const char* LogTypeToString(LogType type)
{
	switch (type){
    case LogType::Log: return "LOG";
    case LogType::Warning: return "WARNING";
    case LogType::Error: return "ERROR";
    case LogType::Success: return "SUCCESS";
    case LogType::Call: return "CALL";
    default: return "Unknown";
	}
}

// Convert enum to string
inline const char* LogCategoryToString(LogCategory category) {
    switch (category) {
    case LogCategory::Default: return "Default";
    case LogCategory::Engine: return "Engine";
    case LogCategory::Scene: return "Scene";
    case LogCategory::Viewport: return "Viewport";
    case LogCategory::GameElement: return "GameElement";
    case LogCategory::GameComponent: return "GameComponent";
    case LogCategory::Game: return "Game";
    case LogCategory::Player: return "Player";
    case LogCategory::UI: return "UI";
    case LogCategory::Shader: return "Shader";
    case LogCategory::Texture: return "Texture";
    case LogCategory::Material: return "Material";
    case LogCategory::Renderer: return "Renderer";
    default: return "Unknown";
    }
}

//Macro for default console stream message
#define RAW_LOG(Message) std::cout<<Message<<"\n"


//Macro for Advanced Console Logging

inline void LogMessage(const std::string& message, LogCategory category = LogCategory::Default, LogType type = LogType::Log, const char* color = CONSOLE_DEFAULT_COLOR) {

    const char* LogTypeColor;

    if (type == LogType::Error) LogTypeColor = CONSOLE_COLOR_RED;
    else if (type == LogType::Warning) LogTypeColor = CONSOLE_COLOR_YELLOW;
    else if (type == LogType::Success) LogTypeColor = CONSOLE_COLOR_BRIGHT_GREEN;
    else if (type == LogType::Call) LogTypeColor = CONSOLE_COLOR_BRIGHT_BLUE;
    else LogTypeColor = CONSOLE_COLOR_WHITE;
    


    std::cout << "[" << LogCategoryToString(category) << "] " << LogTypeColor <<"<"<<LogTypeToString(type)<< "> : "<< color << message << CONSOLE_COLOR_RESET << "\n";
}
//calls log function using default parameters
#define ENGINE_LOG(...) LogMessage(__VA_ARGS__)
