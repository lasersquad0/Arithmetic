#pragma once

#define WIN32_LEAN_AND_MEAN  // Exclude rarely-used stuff from Windows headers
#include <windows.h>
#include "Parameters.h"
#include "Utils.h"

#define PARAM_BUFSIZE 20

#define CONFIG_SECTION U("ARPacker")
#define CONFIG_PARAM_BLOCKSIZE U("BlockSize")
#define CONFIG_PARAM_MODEL U("Model")
#define CONFIG_PARAM_CODER U("Coder")
#define CONFIG_PARAM_THREADS U("Threads")
#define CONFIG_PARAM_STREAMMODE U("StreamMode")
#define CONFIG_PARAM_LOGFILENAME U("LogFileName")

class PluginParameters : public Parameters
{
public:
    string_t LOGFILENAME;

    // It is assumed that IniFileName already initialized with proper value from PackSetDefaultParams  
    // NOTE! Logger is not initialized yet, do not call it from this function
    void LoadFromIni(const string_t& IniFile)
    {
        char_t value[PARAM_BUFSIZE];

        BLOCK_SIZE = GetPrivateProfileInt(CONFIG_SECTION, CONFIG_PARAM_BLOCKSIZE, (uint32_t)BLOCK_SIZE, IniFile.c_str());
        THREADS = GetPrivateProfileInt(CONFIG_SECTION, CONFIG_PARAM_THREADS, THREADS, IniFile.c_str());
        GetPrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_MODEL, ModelTypeCode[(uint)MODEL_TYPE].c_str(), value, PARAM_BUFSIZE, IniFile.c_str());
        MODEL_TYPE = (ModelType)ModelIdByName(value);
        GetPrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_CODER, CoderNames[(uint)CODER_TYPE].c_str(), value, PARAM_BUFSIZE, IniFile.c_str());
        CODER_TYPE = (CoderType)CoderIdByName(value);
        GetPrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_STREAMMODE, BooolToStr(!BLOCK_MODE).c_str(), value, PARAM_BUFSIZE, IniFile.c_str());
        BLOCK_MODE = !StrToBoool(value);

        LOGFILENAME.resize(MAX_PATH);
        GetPrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_LOGFILENAME, LOGGER_FILE_NAME, LOGFILENAME.data(), MAX_PATH, IniFile.c_str());
    }

    void SaveToIni(const string_t& IniFile)
    {
        WritePrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_BLOCKSIZE, std::to_wstring(BLOCK_SIZE).c_str(), IniFile.c_str());
        WritePrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_MODEL, ModelTypeCode[(uint)MODEL_TYPE].c_str(), IniFile.c_str());
        WritePrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_CODER, CoderNames[(uint)CODER_TYPE].c_str(), IniFile.c_str());
        WritePrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_THREADS, std::to_wstring(THREADS).c_str(), IniFile.c_str());
        WritePrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_STREAMMODE, BooolToStr(!BLOCK_MODE).c_str(), IniFile.c_str());
        WritePrivateProfileString(CONFIG_SECTION, CONFIG_PARAM_LOGFILENAME, LOGFILENAME.c_str(), IniFile.c_str());
    }

    ModelType ModelIdByName(wchar_t* modelName)
    {
        for (uint i = 0; i < sizeof(ModelTypeCode) / sizeof(ModelTypeCode[0]); i++)
        {
            if (ModelTypeCode[i] == modelName)
                return (ModelType)i;
        }
        return (ModelType)0;
    }

    CoderType CoderIdByName(wchar_t* coderName)
    {
        for (uint i = 0; i < sizeof(CoderNames) / sizeof(CoderNames[0]); i++)
        {
            if (CoderNames[i] == coderName)
                return (CoderType)i;
        }
        return (CoderType)0;
    }
};

