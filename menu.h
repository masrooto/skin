#include "SDK/weapon/C_EconEntity.h"

#include "../ext/skindb.h"

#include "window/window.hpp"
#include "UI/ImGuiTheme.h"
#include "Storage/LocalStorage.h"

static WeaponsEnum CurrentWeaponDef;

static int selectedSkinIndex = 0;
static uint16_t selectedMusicKitIndex = static_cast<uint16_t>(MusicKit::CounterStrike2);

// Menu visibility state
static bool MenuOpen = true;

// Local storage
static localstorage::LocalStorageManager* storageManager = nullptr;
static std::string currentProfileName = "Default";
static char profileNameBuffer[256] = "Default";

void RenderMusicKitTab()
{
    const std::vector<MusicKit_t>& availableMusicKits = musicKits;

    // Safety: no music kits
    if (availableMusicKits.empty())
    {
        if (ImGui::BeginCombo("Select Music Kit", ""))
            ImGui::EndCombo();
        return;
    }

    // Sync selected index from current equipped kit
    for (uint16_t i = 0; i < availableMusicKits.size(); i++)
    {
        if (availableMusicKits[i].id == skinManager->MusicKit.id)
        {
            selectedMusicKitIndex = i;
            break;
        }
    }

    // Clamp just in case
    if (selectedMusicKitIndex < 0 ||
        selectedMusicKitIndex >= static_cast<int>(availableMusicKits.size()))
    {
        selectedMusicKitIndex = 0;
    }

    const char* preview = availableMusicKits[selectedMusicKitIndex].name.c_str();
    if (ImGui::BeginCombo("Select Music Kit", preview))
    {
        for (int i = 0; i < static_cast<int>(availableMusicKits.size()); i++)
        {
            bool isSelected = (selectedMusicKitIndex == i);
            if (ImGui::Selectable(availableMusicKits[i].name.c_str(), isSelected))
                selectedMusicKitIndex = i;

            if (isSelected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }

    // Apply selected music kit
    // index 0 = default / no kit (same idea as skins)
    if (selectedMusicKitIndex != 0)
        skinManager->MusicKit = availableMusicKits[selectedMusicKitIndex];
}

void RenderWeaponTab()
{
    const std::vector<SkinInfo_t> availableSkins = skindb->GetWeaponSkins(CurrentWeaponDef);

    // Safety: ensure selectedSkinIndex is valid for this availableSkins
    if (availableSkins.empty()) {
        // no skins for this weapon: show an empty/placeholder preview
        if (ImGui::BeginCombo("Select Skin", "")) {
            ImGui::EndCombo();
        }
        return;
    }

    //if (selectedSkinIndex < 0 || selectedSkinIndex >= static_cast<int>(availableSkins.size()))
    //    selectedSkinIndex = 0; // clamp or reset when changing weapon

	selectedSkinIndex = skinManager->GetSkinIndexFromArray(availableSkins, skinManager->GetSkin(CurrentWeaponDef));

    const char* preview = availableSkins[selectedSkinIndex].name.c_str();
    if (ImGui::BeginCombo("Select Skin", preview))
    {
        for (int i = 0; i < static_cast<int>(availableSkins.size()); i++)
        {
            bool isSelected = (selectedSkinIndex == i);
            if (ImGui::Selectable(availableSkins[i].name.c_str(), isSelected))
                selectedSkinIndex = i;
            if (isSelected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }

    if (selectedSkinIndex != 0) // keep existing semantic for default slot 0
		skinManager->AddSkin(availableSkins[selectedSkinIndex]);

	//if (ImGui::Button("Force Update")) not needed or working
	//	ForceUpdate = true;
}


void RenderMenu()
{
	if (!MenuOpen)
		return;

	// Set fixed menu size and position so Save area is visible without scrolling
	ImGui::SetNextWindowSize(ImVec2(900, 520), ImGuiCond_Appearing);
	ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_Appearing);

	// Use a fixed title, remove close button (pass nullptr), disable collapsing, and prevent resizing
	if (!ImGui::Begin("Cheatglobal Cs2 Skin Changer", nullptr, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize))
	{
		ImGui::End();
		return;
	}

	// Sidebar tabs
	static int active_tab = 0; // 0: Weapon, 1: MusicKit

	ImGui::BeginChild("Sidebar", ImVec2(120, 0), true);
	{
		if (ImGui::Button("Skins", ImVec2(100, 30))) active_tab = 0;
		if (ImGui::Button("MusicKit", ImVec2(100, 30))) active_tab = 1;
	}
	ImGui::EndChild();

	ImGui::SameLine();

	// Right pane: main content first, profile panel below (so Select Skin is on top)
	ImGui::BeginChild("RightPane", ImVec2(0, 0), false);
	{
		// Main content area: reserve bottom space for SavePanel by using negative height
		ImGui::BeginChild("Content", ImVec2(0, -140), false);
		{
			switch (active_tab)
			{
			case 0:
				RenderWeaponTab();
				break;
			case 1:
				RenderMusicKitTab();
				break;
			}
		}
		ImGui::EndChild();

		// Save panel anchored below content (inside page)
		ImGui::BeginChild("SavePanel", ImVec2(0, 140), true);
		{
			ImGui::Text("Save Profile");
			ImGui::InputText("Profile Name", profileNameBuffer, IM_ARRAYSIZE(profileNameBuffer));
			if (ImGui::Button("Save Profile", ImVec2(150, 30)))
			{
				if (storageManager)
				{
					nlohmann::json skinData;
					for (const auto& skin : skinManager->Skins)
					{
						skinData["skins"][std::to_string(skin.weaponType)] = {
							{"paint", skin.Paint},
							{"old_model", skin.bUsesOldModel},
							{"name", skin.name}
						};
					}
					skinData["music_kit"] = {
						{"id", skinManager->MusicKit.id},
						{"name", skinManager->MusicKit.name}
					};
					currentProfileName = profileNameBuffer;
					if (storageManager->SaveConfig(currentProfileName, skinData))
					{
						std::cout << "Profile '" << currentProfileName << "' saved successfully!" << std::endl;
					}
				}
			}
		}
		ImGui::EndChild();

		// Profile panel anchored below save (loads + list)
		ImGui::BeginChild("ProfilePanel", ImVec2(0, 120), true);
		{
			ImGui::Text("Profile Management");
			ImGui::InputText("Profile Name", profileNameBuffer, IM_ARRAYSIZE(profileNameBuffer));

			if (ImGui::Button("Load Profile", ImVec2(150, 30)))
			{
				if (storageManager)
				{
					currentProfileName = profileNameBuffer;
					auto loadedData = storageManager->LoadConfig(currentProfileName);
					if (!loadedData.is_null() && loadedData.contains("skins"))
					{
						for (auto& [weaponId, skinInfo] : loadedData["skins"].items())
						{
							if (skinInfo.contains("paint") && skinInfo.contains("old_model"))
							{
								SkinInfo_t skin;
								skin.Paint = skinInfo["paint"].get<int>();
								skin.bUsesOldModel = skinInfo["old_model"].get<bool>();
								skin.name = skinInfo["name"].get<std::string>();
								skin.weaponType = static_cast<WeaponsEnum>(std::stoi(weaponId));
								skinManager->AddSkin(skin);
							}
						}
					}
					if (!loadedData.is_null() && loadedData.contains("music_kit"))
					{
						skinManager->MusicKit.id = loadedData["music_kit"]["id"].get<uint16_t>();
						skinManager->MusicKit.name = loadedData["music_kit"]["name"].get<std::string>();
					}
					ForceUpdate = true;
					std::cout << "Profile '" << currentProfileName << "' loaded and marked to apply." << std::endl;
				}
			}

			ImGui::Separator();
			ImGui::Text("Available Profiles:");
			if (storageManager)
			{
				auto profiles = storageManager->GetAllProfiles();
				if (profiles.empty())
					ImGui::TextDisabled("No profiles found");
				else
				{
					for (const auto& profile : profiles)
						ImGui::BulletText(profile.c_str());
				}
			}
		}
		ImGui::EndChild();
	}
	ImGui::EndChild();

	ImGui::End();
}

void OnFrame()
{
    // Insert key to toggle menu
    static bool lastInsertState = false;
    bool currentInsertState = (GetAsyncKeyState(VK_INSERT) & 0x8000) != 0;
    
    if (currentInsertState && !lastInsertState)
    {
        MenuOpen = !MenuOpen;
    }
    lastInsertState = currentInsertState;

    overlay::Render();
    RenderMenu();
    overlay::EndRender();
}

//bool MenuOpen = true;
void MenuThread()
{
	while (true)
	{
		Sleep(10);

		//if (GetAsyncKeyState(VK_INSERT) & 1)
		//	MenuOpen = !MenuOpen;
        //
		//if (!MenuOpen)
		//	continue;

        OnFrame();
	}
}

void UpdateActiveMenuDef(const uintptr_t localPlayer)
{
	const uintptr_t activeWeapon = mem.Read<uintptr_t>(localPlayer + Offsets::m_pClippingWeapon);

	const uintptr_t activeItem = activeWeapon + Offsets::m_AttributeManager + Offsets::m_Item;

	CurrentWeaponDef = mem.Read<WeaponsEnum>(activeItem + Offsets::m_iItemDefinitionIndex);
}

void InitMenu(const bool autoThread = false)
{
	overlay::Setup();
	
	// Apply modern theme
	ImGuiTheme::SetModernDarkTheme();
	
	// Initialize cloud client
	storageManager = new localstorage::LocalStorageManager();
	
    if (autoThread)
    {
        std::thread menuthread(MenuThread);
        menuthread.detach();
    }

	// Set console window title for clarity
	SetConsoleTitleA("Cheatglobal Cs2 skin Changer");

	std::cout << "Menu Setup\n";
	std::cout << "Press INSERT to toggle menu\n";
	std::cout << "Profile storage enabled! Saving to: " << storageManager->GetConfigPath() << "\n";
}