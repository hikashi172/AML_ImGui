#include <GLES2/gl2.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "imgui.h"
#include <string>

bool isEditorOpen = false;
float targetPosX = 200.0f;
float targetPosY = 200.0f;
float targetSize = 80.0f;

GLuint texSetting = 0;
GLuint texHud = 0;

GLuint LoadTextureFromPNG(const char* filepath) {
    int width, height, channels;
    unsigned char* data = stbi_load(filepath, &width, &height, &channels, 4);
    if (!data) return 0;

    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    stbi_image_free(data);
    return textureID;
}

// Tawagin isang beses sa ImGui initialization
void InitMyTextures() {
    const char* base = "/storage/emulated/0/Android/data/com.rockstargames.gtasa/files/MyhudMod/";
    texSetting = LoadTextureFromPNG((std::string(base) + "setting.png").c_str());
    texHud     = LoadTextureFromPNG((std::string(base) + "hud.png").c_str());
}

// Helper para sa invisible clickable area sa ibabaw ng hud.png
bool InvisibleHitbox(const char* id, float x, float y, float w, float h) {
    ImGui::SetCursorPos(ImVec2(x, y));
    return ImGui::InvisibleButton(id, ImVec2(w, h));
}

// Ilagay sa loob ng OnImGuiDraw()
void RenderMyHudMod() {
    ImGuiIO& io = ImGui::GetIO();
    float screenW = io.DisplaySize.x;
    float screenH = io.DisplaySize.y;
    float moveSpeed = 8.0f;

    // 1. KAPAG SARADO ANG EDITOR -> IPAKITA ANG SETTING.PNG
    if (!isEditorOpen) {
        ImGui::SetNextWindowPos(ImVec2(320.0f, 40.0f)); // Pwesto sa tabi ng radar
        ImGui::SetNextWindowSize(ImVec2(80.0f, 80.0f));
        ImGui::Begin("SettingBtnWin", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings);
        
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1, 1, 1, 0.2f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(1, 1, 1, 0.4f));
        
        if (ImGui::ImageButton((void*)(intptr_t)texSetting, ImVec2(65.0f, 65.0f), ImVec2(0,0), ImVec2(1,1), 0)) {
            isEditorOpen = true;
        }
        
        ImGui::PopStyleColor(3);
        ImGui::End();
    } 
    // 2. KAPAG PININDOT ANG SETTING.PNG -> BUONG HUD.PNG + INVISIBLE BUTTONS
    else {
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(screenW, screenH));
        ImGui::Begin("HudEditorOverlay", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings);

        // I-draw ang hud.png nang buong screen
        ImGui::SetCursorPos(ImVec2(0, 0));
        ImGui::Image((void*)(intptr_t)texHud, ImVec2(screenW, screenH));

        // Proportional hitboxes base sa screen resolution ng phone mo
        // UP, DOWN, LEFT, RIGHT
        InvisibleHitbox("##Up",    screenW * 0.29f, screenH * 0.30f, screenW * 0.08f, screenH * 0.13f);
        if (ImGui::IsItemActive()) targetPosY -= moveSpeed;

        InvisibleHitbox("##Down",  screenW * 0.29f, screenH * 0.56f, screenW * 0.08f, screenH * 0.13f);
        if (ImGui::IsItemActive()) targetPosY += moveSpeed;

        InvisibleHitbox("##Left",  screenW * 0.19f, screenH * 0.43f, screenW * 0.08f, screenH * 0.13f);
        if (ImGui::IsItemActive()) targetPosX -= moveSpeed;

        InvisibleHitbox("##Right", screenW * 0.39f, screenH * 0.43f, screenW * 0.08f, screenH * 0.13f);
        if (ImGui::IsItemActive()) targetPosX += moveSpeed;

        // + SIZE at - SIZE
        InvisibleHitbox("##SizePlus",  screenW * 0.64f, screenH * 0.40f, screenW * 0.19f, screenH * 0.10f);
        if (ImGui::IsItemActive()) targetSize += 2.0f;

        InvisibleHitbox("##SizeMinus", screenW * 0.64f, screenH * 0.52f, screenW * 0.19f, screenH * 0.10f);
        if (ImGui::IsItemActive()) targetSize -= 2.0f;

        // RESET at BACK (single tap)
        if (InvisibleHitbox("##Reset", screenW * 0.25f, screenH * 0.78f, screenW * 0.20f, screenH * 0.11f)) {
            targetPosX = 200.0f;
            targetPosY = 200.0f;
            targetSize = 80.0f;
        }

        if (InvisibleHitbox("##Back", screenW * 0.55f, screenH * 0.78f, screenW * 0.20f, screenH * 0.11f)) {
            isEditorOpen = false;
        }

        ImGui::End();
    }
}
