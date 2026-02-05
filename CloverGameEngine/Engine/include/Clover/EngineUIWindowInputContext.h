#pragma once

//global Engine UI context
struct EngineInputContext {
    bool ViewportHovered = false;
    bool ViewportRightClickActive = false;
};

// Global instance
inline EngineInputContext GlobalEngineInputContext;
