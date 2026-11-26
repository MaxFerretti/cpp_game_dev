#include "character_info_base.hpp"
#include <imgui.h>

static void AttributeSlider(const char* label, int& value, int& spare_points, int max_attribute);

CharacterInfoBase::CharacterInfoBase()
    : Page("Character Info [Base]")
{
}

std::string CharacterInfoBase::Render(Character* character)
{
    std::string next_page;

    ImGui::Text("Character creation page [Base]");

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

    int spare_points = m_max_points - (character->m_strength + character->m_agility + character->m_intelligence + character->m_vitality);

    if (ImGui::BeginTable("attributes", 2, ImGuiTableFlags_SizingFixedFit))
    {
        ImGui::TableSetupColumn("label", ImGuiTableColumnFlags_WidthFixed, 120.0f);
        ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);

        AttributeSlider("Strength", character->m_strength, spare_points, m_max_attribute);
        AttributeSlider("Agility", character->m_agility, spare_points, m_max_attribute);
        AttributeSlider("Intelligence", character->m_intelligence, spare_points, m_max_attribute);
        AttributeSlider("Vitality", character->m_vitality, spare_points, m_max_attribute);

        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImVec4 color = spare_points > 0 ? ImVec4(1.0f, 0.8f, 0.2f, 1.0f) : ImVec4(0.4f, 1.0f, 0.4f, 1.0f);
    ImGui::TextColored(color, "Spare points: %d / %d", spare_points, m_max_points);

    ImGui::Spacing();
    ImGui::SeparatorText("Class");

    // Class 
    ImGui::Text("%s", character->m_class.c_str());

    ImGui::Spacing();
    ImGui::SeparatorText("Clan Color");
    // Clan color selection
    ImGui::TextColored(ImVec4(character->m_clan_color.x, character->m_clan_color.y, character->m_clan_color.z, character->m_clan_color.w), "CLAN");

    ImGui::EndChild();

    // Footer: bottone allineato a destra
    ImGui::Separator();
    const float button_width = 150.0f;
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - button_width);

    ImGui::BeginDisabled(spare_points > 0);
    if (ImGui::Button("Next >", ImVec2(button_width, 0.0f)))
    {
        next_page = "Character Info [Advanced]";
    }
    ImGui::EndDisabled();

    return next_page;
}

static void AttributeSlider(const char* label, int& value, int& spare_points, int max_attribute)
{
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);

    ImGui::TableSetColumnIndex(1);
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::PushID(label); // Assign an unique ID to the slider based on the label to avoid ID conflicts in the table, all sliders are "##value"


    int old_value = value;
    if (ImGui::SliderInt("##value", &value, 0, max_attribute, "%d", ImGuiSliderFlags_AlwaysClamp))
    {
        // check if the new value exceeds the available spare points
        int delta = value - old_value;
        if (delta > spare_points)
        {
            value = old_value + spare_points;
        }
        spare_points -= value - old_value;
    }

    ImGui::PopID();
}