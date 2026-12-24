#pragma region COPYRIGHT
/* ===========================================================================
 *              (C) Copyright 2025 - Islands-Engine - Ian Miller             *
 =============================================================================
 *  This program is free software: you can redistribute it and/or modify     *
 *  it under the terms of the GNU Affero General Public License as           *
 *  published by the Free Software Foundation, either version 3 of the       *
 *  License, or (at your option) any later version.                          *
 *                                                                           *
 *  This program is distributed in the hope that it will be useful,          *
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of           *
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the            *
 *  GNU Affero General Public License for more details.                      *
 *                                                                           *
 *  You should have received a copy of the GNU Affero General Public License *
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.   *
 ============================================================================*/
#include <filesystem>
#include <island/gui/roster.hpp>
#include <test/gui/gui.internal.hpp>

namespace {

constexpr STRING::Hot PAGE = "build/kept.gui";
constexpr STRING::Hot DAY = "build/kept.sheet.gui";
constexpr STRING::Hot NIGHT = "build/kept.sheet.dark.gui";
constexpr STRING::Hot SHEET = "sheet", PLATE = "plate";
constexpr GFX::Color HAND = {0.0f, 1.0f, 0.0f, 1.0f};

void author(STRING::Hot path, const String &text) {
  std::filesystem::create_directories("build");
  IO::STREAMS::Output(path) << text;
}

auto plate(const String &color) -> String {
  return "style plate color=" + color + " size=9 border=2\n" +
         "style mark color=#404040ff\n" + "style quick quick=true border=2\n" +
         "style door style=plate color=#606060ff size=12\n";
}

auto dressed(GUI::Handle page, STRING::Hot style = PLATE) -> Status {
  return GUI::set(page, SHEET, GUI::Style{style});
}

auto lands(GUI::Handle page) -> Flag {
  const auto look = GUI::GET::style(page, PLATE);
  return ::dressed(page) == 0 && GUI::GET::color(page, SHEET) == look.color &&
         GUI::GET::size(page, SHEET) == look.size &&
         GUI::GET::border(page, SHEET) == look.border;
}

auto rewrites(GUI::Handle page, STRING::Hot style) -> Flag {
  constexpr Float BEHIND = 7.0f;
  Whole node = GUI::PARENTLESS;
  if (::dressed(page, style) != 0 || GUI::find(page, SHEET, node) != 0)
    return false;
  auto &border = GUI::STATE::documents[page].nodes[node].properties.border;
  const Float stood = border;
  border = BEHIND;
  ::dressed(page, style);
  const Flag wrote = border != BEHIND;
  border = stood;
  return wrote;
}

Status written(GUI::Handle page) {
  Status status =
    check("kept an unchanged style is not written", !::rewrites(page, PLATE));
  status |=
    check("kept a style with an unmarked key is", ::rewrites(page, "quick"));
  ::dressed(page);
  GUI::set(page, SHEET, HAND);
  status |= check("kept a colour by hand gives way", ::lands(page));
  GUI::set(page, SHEET, GUI::Size{20.0f});
  status |= check("kept a size by hand gives way", ::lands(page));
  const auto look = GUI::GET::look(page, SHEET);
  ::dressed(page, "mark");
  status |= check("kept another style gives way", ::lands(page));
  ::dressed(page, "mark");
  GUI::put(page, SHEET, look);
  GUI::set(page, SHEET, GUI::Size{20.0f});
  return status | check("kept a look put back gives way", ::lands(page));
}

Status restated(GUI::Handle page) {
  ::dressed(page, "door");
  GUI::put(page, SHEET, GUI::GET::look(page, SHEET));
  GUI::clean(page);
  return check(
    "kept a restated value writes once",
    ::dressed(page, "door") == 0 && !GUI::GET::dirty(page) &&
      GUI::GET::size(page, SHEET) == 12.0f && ::lands(page));
}

Status meant(GUI::Handle page) {
  const auto color = GUI::GET::color(page, SHEET);
  GUI::set(page, SHEET, color);
  const auto look = GUI::GET::look(page, SHEET);
  Status status = check("kept the same colour by hand", ::lands(page));
  GUI::put(page, SHEET, look);
  ::dressed(page);
  GUI::dye(GUI::LIGHT, {{PLATE, "color", HAND}});
  status |= check(
    "kept a dye reaches it",
    GUI::GET::color(page, SHEET) == HAND && ::lands(page));
  GUI::set(page, SHEET, color);
  GUI::dye(GUI::LIGHT, {});
  status |= check("kept a dye taken back", ::lands(page));
  GUI::set(page, SHEET, HAND);
  status |= check(
    "kept a live edit", GUI::restyle(page, PLATE, "color", "#123456ff") == 0 &&
                          GUI::restyle(page, PLATE, "size", "12") == 0 &&
                          ::lands(page));
  return status;
}

Status turned(GUI::Handle page) {
  const auto day = GUI::GET::color(page, SHEET);
  GUI::theme(GUI::DARK);
  Status status =
    check("kept a theme", ::lands(page) && GUI::GET::color(page, SHEET) != day);
  ::author(DAY, ::plate("#abcdefff"));
  GUI::theme(GUI::LIGHT);
  status |= check(
    "kept a reloaded sheet",
    ::lands(page) && GUI::GET::color(page, SHEET) != day);
  return status;
}

}  // namespace

Status kept() {
  ::author(DAY, ::plate("#101010ff"));
  ::author(NIGHT, ::plate("#e0e0e0ff"));
  ::author(PAGE, "style=" + String(DAY) + "\npanel sheet style=plate\n");
  const auto page = GUI::load(PAGE);
  Status status = check("kept loads", page != GUI::NONE);
  status |= ::written(page);
  status |= ::restated(page);
  status |= ::meant(page);
  status |= ::turned(page);
  GUI::remove(page);
  return status;
}
