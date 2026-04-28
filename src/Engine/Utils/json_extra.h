#pragma once
#include "json.hpp" // ....MEH.... 

struct AEVec2;
struct AEVec3;
struct AEVec4;
struct AETransform2D;
nlohmann::json& operator << (nlohmann::json& j, const AEVec2& vec);
AEVec2& operator >> (const nlohmann::json& j, AEVec2& vec);

nlohmann::json& operator << (nlohmann::json& j, const AEVec3& vec);
AEVec3& operator >> (const nlohmann::json& j, AEVec3& vec);

nlohmann::json& operator << (nlohmann::json& j, const AEVec4& vec);
AEVec4& operator >> (const nlohmann::json& j, AEVec4& vec);

nlohmann::json& operator << (nlohmann::json& j, const AETransform2D& vec);
AETransform2D& operator >> (const nlohmann::json& j, AETransform2D& vec);


void SaveJsonToFile(nlohmann::json& j, const char* filename);
void ReadJsonFromFile(nlohmann::json& j, const char* filename);