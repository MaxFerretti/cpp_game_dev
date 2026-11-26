#include "character_info_advanced.hpp"
#include <imgui.h>

static void AttributeText(const char* label, int& value);

CharacterInfoAdvanced::CharacterInfoAdvanced()
    : Page("Character Info [Advanced]")
{
    m_class_index = 0;
}

std::string CharacterInfoAdvanced::Render(Character* character)
{
    std::string next_page = std::string();

    ImGui::Text("Character creation page [Advanced]");

    // Footer space calculation
    const ImGuiStyle& style = ImGui::GetStyle();
    float footer_height = style.ItemSpacing.y + style.SeparatorSize + ImGui::GetFrameHeightWithSpacing();

    ImGui::BeginChild("content", ImVec2(0.0f, -footer_height));

    ImGui::SeparatorText("Identity");
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Name");
    ImGui::SameLine(120.0f);
    ImGui::SetNextItemWidth(250.0f);
    ImGui::InputText("##name", character->m_name, IM_COUNTOF(character->m_name));

    ImGui::Spacing();
    ImGui::SeparatorText("Attributes");

    if (ImGui::BeginTable("attributes", 2, ImGuiTableFlags_SizingFixedFit))
    {
        ImGui::TableSetupColumn("label", ImGuiTableColumnFlags_WidthFixed, 120.0f);
        ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);

        AttributeText("Strength", character->m_strength);
        AttributeText("Agility", character->m_agility);
        AttributeText("Intelligence", character->m_intelligence);
        AttributeText("Vitality", character->m_vitality);

        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImGui::SeparatorText("Class");

    // Class selection
    if (ImGui::Combo("##class", &m_class_index, m_class_names, IM_ARRAYSIZE(m_class_names)))
    {
        // Apply the selected class to the character
        character->m_class = m_class_names[m_class_index];
    }

    ImGui::Spacing();
    ImGui::SeparatorText("Clan Color");
    // Clan color selection
    ImGui::ColorEdit4("##clanColor", (float*)&character->m_clan_color);

    ImGui::EndChild();
    
        
     // Footer: right-aligned button
    ImGui::Separator();
    const float button_width = 150.0f;
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - button_width);

    if (ImGui::Button("< Previous", ImVec2(button_width, 0.0f)))
    {
        next_page = "Character Info [Base]";
    }


    return next_page;
}

static void AttributeText(const char* label, int& value)
{
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);

    ImGui::TableSetColumnIndex(1);
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::PushID(label); // Assign an unique ID to the slider based on the label to avoid ID conflicts in the table, all sliders are "##value"

    ImGui::Text("%d", value);

    ImGui::PopID();
}