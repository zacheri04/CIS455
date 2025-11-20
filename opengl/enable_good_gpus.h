#pragma once

extern "C"
{
#ifdef _WIND32
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
    __declspec(dllexport) unsigned int NvOptimusEnablement = 0x00000001;
#endif
}
