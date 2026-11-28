#pragma once

#include "ArchiveHeader.h"

#define PLUGIN_NAME "ARPacker"
#define LOGGER_FILE_NAME U("ARPackerX.log") // we need _T() here 

constexpr auto LOGGER_NAME = "TCPluginLogger"; //TODO we have Global::LOGGER_NAME may be use it instead of constexpr

string_t BooolToStr(bool Value); // function for convert bool Value to string '0' or '1'
bool StrToBoool(const string_t& Value); // function to convert string value to the bool ('1','yes','true'=true; all the others=false) 
//void WCHARtoChar(char* dest, wchar_t* src); // assuming that dest buffer is large enough
//void CharToWCHAR(wchar_t* dest, const char* src); // assuming that dest buffer is large enough
uint MakeTCTime(time_t tt);
char_t* ExtractFileNameW(char_t* path);
string_t ExtractFileDirW(const char_t* FileName);
//uint32_t ParseBlockSize(std::string s); // s is by value intentionally

void StringListFromDeleteList(char* DeleteList, vect_string_t& StringList);
void StringListFromDeleteList(wchar_t* DeleteList, vect_string_t& StringList);