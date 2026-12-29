#include "ui.h"

#include <functional>

/**
 * @param name Macro name shown on the card.
 * @param macro Macro configuration used to build the controls.
 * @return A bordered card containing the macro's editable settings.
 */
part<Border> buildMacroCard(const std::string& name, const json& macro) {
  // this card is built from the saved config, so it reflects the current macro state
  bool enabled = macro.contains("Enabled") && macro["Enabled"].get<bool>();

  auto inner = mkpart<Vertical>();
  int rows = 0;

  auto title = mkpart<Label>(StyledText().bold(name));
  title->fg_color = enabled ? Color(158, 206, 106) : Color(96, 100, 130);
  addMacroCardRow(inner, title, rows);

  auto border = mkpart<Border>();
  border->fixed_height = rows + 2;
  border->height = rows + 2;
  border->set_color(enabled ? Color(158, 206, 106) : Color(41, 46, 66));
  border->add(inner);

  // the toggle is the master switch for this macro
  auto checkbox = mkpart<Checkbox>(StyledText("   Enabled"), enabled);
  checkbox->text_color = enabled ? Color(158, 206, 106) : Color(96, 100, 130);
  checkbox->focus_color = enabled ? Color(158, 206, 106) : Color(96, 100, 130);
  checkbox->hover_color = enabled ? Color(158, 206, 106) : Color(96, 100, 130);
  checkbox->on_change = [name, border, checkbox](bool enabled) {
    handleMacroToggle(name, border, checkbox, enabled);
  };
  addMacroCardRow(inner, checkbox, rows);

  // base key fields for every macro
  addMacroFieldRow(inner, "Mod Key", macro.value("Mod Key", std::string("")), name,
    [name](std::string value) { setMacroFieldValue(name, "Mod Key", std::move(value)); }, rows);

  addMacroFieldRow(inner, "Key", macro.value("Key", std::string("")), name,
    [name](std::string value) { setMacroFieldValue(name, "Key", std::move(value)); }, rows);

  if (macro.contains("Slots")) {
    auto section = mkpart<Label>("-- Slots");
    section->fg_color = Color(150, 155, 180);
    addMacroCardRow(inner, section, rows);
    for (auto &[slotName, slotVal] : macro["Slots"].items()) {
      const std::string slotKey(slotName);
      addMacroFieldRow(inner, slotKey, slotVal.get<std::string>(), name,
        [name, slotKey](std::string value) { setMacroSlotValue(name, slotKey, std::move(value)); }, rows);
    }
  }

  if (macro.contains("Extra")) {
    auto section = mkpart<Label>("-- Extra");
    section->fg_color = Color(150, 155, 180);
    addMacroCardRow(inner, section, rows);
    for (auto &[extraName, extraVal] : macro["Extra"].items()) {
      const std::string extraKey(extraName);
      std::string initial;
      if (extraVal.is_string()) {
        initial = extraVal.get<std::string>();
      } else if (extraVal.is_boolean()) {
        initial = extraVal.get<bool>() ? "true" : "false";
      }

      if (name == "Pearl Catch" && extraKey == "Speed") {
        auto row = mkpart<Horizontal>();
        auto label = mkpart<Label>(extraKey);
        label->fg_color = Color(150, 155, 180);

        auto dropdown = mkpart<Dropdown>(gApp);
        dropdown->set_options({"Slow", "Medium", "Fast"});
        dropdown->selected_index = initial == "Slow" ? 0 : initial == "Fast" ? 2 : 1;
        dropdown->fixed_width = dropdown->width = 22;

        auto changeHandler = saveMacroField(name,
          [name, extraKey](std::string value) { setMacroExtraValue(name, extraKey, std::move(value)); });
        dropdown->on_change = [changeHandler](int, std::string value) {
          changeHandler(std::move(value));
        };

        row->add(label);
        row->add(dropdown);
        addMacroCardRow(inner, row, rows);
      } else {
        addMacroFieldRow(inner, extraKey, initial, name,
          [name, extraKey](std::string value) { setMacroExtraValue(name, extraKey, std::move(value)); }, rows);
      }
    }
  }

  inner->fixed_height = rows;
  inner->height = rows;

  border->fixed_height = rows + 2;
  border->height = rows + 2;

  return border;
}