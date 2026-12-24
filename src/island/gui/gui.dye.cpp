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
#pragma endregion
#include <algorithm>
#include <optional>
#include <island/gui/gui.internal.hpp>
#include <island/gui/parse.inks.hpp>
#include <island/gui/parse.internal.hpp>
#include <island/gui/translate.internal.hpp>

namespace {

using Table = Map<String, Map<String, String>>;
using Colours = std::array<std::optional<GFX::Color>, GUI::INKED>;
constexpr Whole NAME = 1;

auto keyed(const String &token) -> String {
  return token.substr(0, token.find('='));
}

auto placed(const String &key) -> Whole {
  const auto found =
    std::ranges::find(GUI::PARSE::INKS, key, &GUI::PARSE::Ink::key);
  return static_cast<Whole>(found - GUI::PARSE::INKS.begin());
}

auto tabled(const Vector<GUI::Dye> &dyes) -> Table {
  Table table;
  for (const auto &[style, key, color] : dyes)
    table[String(style)][String(key)] = GUI::TRANSLATE::shade(color);
  return table;
}

auto tinted(const Vector<String> &tokens) -> Colours {
  Colours colours = {};
  for (const auto &token : tokens) {
    const Whole ink = ::placed(::keyed(token));
    auto color = GFX::COLORS::CLEAR;
    if (
      ink != GUI::INKED &&
      GUI::PARSE::read(token.substr(token.find('=') + 1), color) == 0)
      colours[ink] = color;
  }
  return colours;
}

void recolour(GUI::Node &node, const Map<const String *, Colours> &dressed) {
  node.whole = nullptr;
  for (Whole ink = 0; ink < GUI::INKED; ink += 1) {
    if (node.worn[ink] == nullptr) continue;
    auto &field = node.properties.*GUI::PARSE::INKS[ink].field;
    field = dressed.at(node.worn[ink])[ink].value_or(field);
  }
}

void recolour(GUI::Document &entry) {
  for (const auto &fields : entry.sheet)
    entry.styles[fields[NAME]] = GUI::flatten(entry, fields);
  Map<const String *, Colours> dressed;
  for (const auto &[name, tokens] : entry.styles)
    dressed[&name] = ::tinted(tokens);
  for (auto &node : entry.nodes) ::recolour(node, dressed);
  entry.dirty = true;
  entry.restructured = true;
}

}  // namespace

auto GUI::flatten(const Document &entry, const Vector<String> &fields)
  -> Vector<String> {
  Vector<String> parents, tokens;
  for (Whole index = NAME + 1; index < fields.size(); index += 1)
    if (fields[index].starts_with(PARSE::STYLE)) {
      const auto &from =
        entry.styles.at(fields[index].substr(PARSE::STYLE.size()));
      parents.insert(parents.end(), from.begin(), from.end());
    } else
      tokens.push_back(fields[index]);
  tokens.insert(tokens.begin(), parents.begin(), parents.end());
  const auto dyed = STATE::dyes[STATE::shade].find(fields[NAME]);
  if (dyed == STATE::dyes[STATE::shade].end()) return tokens;
  for (auto &token : tokens)
    if (const auto found = dyed->second.find(::keyed(token));
        found != dyed->second.end())
      token = found->first + "=" + found->second;
  return tokens;
}

void GUI::wear(Node &node, const String &token, const String *style) {
  const Whole ink = ::placed(::keyed(token));
  if (ink != INKED) node.worn[ink] = style;
}

void GUI::bare(Node &node, GFX::Color Properties::*field) {
  const auto found = std::ranges::find(PARSE::INKS, field, &PARSE::Ink::field);
  auto &style = node.worn[static_cast<Whole>(found - PARSE::INKS.begin())];
  if (style != nullptr) node.whole = nullptr;
  style = nullptr;
}

void GUI::dye(Theme shade, const Vector<Dye> &dyes) {
  auto table = ::tabled(dyes);
  if (table == STATE::dyes[shade]) return;
  STATE::dyes[shade] = std::move(table);
  if (STATE::shade != shade) return;
  for (auto &entry : STATE::documents)
    if (entry.live) ::recolour(entry);
}
