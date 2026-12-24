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
#include <island/gui/gui.internal.hpp>
#include <algorithm>
#include <island/gui/parse.internal.hpp>
#include <island/gui/roster.hpp>

namespace STATE = GUI::STATE;

namespace {

constexpr Char JOIN = '=';
constexpr Whole NAME = 1;

auto token(Vector<String> &tokens, const String &key) -> String * {
  String *last = nullptr;
  for (String &each : tokens)
    if (each.starts_with(key + ::JOIN)) last = &each;
  return last;
}

auto shows(const GUI::Node &node, const String &key, const String &value)
  -> Flag {
  GUI::Properties held = node.properties;
  return GUI::PARSE::apply(held, key, value) == 0 && held == node.properties;
}

auto own(const Vector<String> &fields, const String &key) -> String {
  String value;
  for (Whole at = ::NAME + 1; at < fields.size(); at += 1)
    if (fields[at].starts_with(key + ::JOIN))
      value = fields[at].substr(key.size() + 1);
  return value;
}

auto dyed(const String &style, const String &key, const String &value)
  -> String {
  const auto &dyes = STATE::dyes[STATE::shade];
  const auto found = dyes.find(style);
  if (value.empty() || found == dyes.end()) return value;
  const auto dye = found->second.find(key);
  return dye == found->second.end() ? value : dye->second;
}

auto authored(
  const Vector<Vector<String>> &sheet, const String &style, const String &key,
  Whole until) -> String {
  while (until-- > 0) {
    const auto &fields = sheet[until];
    if (fields[::NAME] != style) continue;
    String value = ::own(fields, key);
    for (Whole at = fields.size(); value.empty() && at-- > ::NAME + 1;)
      if (fields[at].starts_with(GUI::PARSE::STYLE))
        value = ::authored(
          sheet, fields[at].substr(GUI::PARSE::STYLE.size()), key, until);
    return ::dyed(style, key, value);
  }
  return {};
}

void carry(
  GUI::Handle document, const String &style, const String &key,
  const String &was, const String &value) {
  const Whole count = STATE::documents[document].nodes.size();
  for (Whole index = 0; index < count; index += 1) {
    auto &node = STATE::documents[document].nodes[index];
    node.whole = nullptr;
    if (!node.live || (node.style != style && node.under != style)) continue;
    const String id = node.id;
    if (!::shows(node, key, was)) continue;
    GUI::PARSE::apply(document, id.c_str(), key, value);
    GUI::wear(STATE::documents[document].nodes[index], key, &style);
  }
}

}  // namespace

void GUI::wear(Node &node, const String &style) {
  if (node.style == style) return;
  node.under = node.style;
  node.style = style;
}

auto GUI::GET::look(Handle document, STRING::Hot id) -> Look {
  Whole index = PARENTLESS;
  if (find(document, id, index) != 0) return {};
  const auto &node = STATE::documents[document].nodes[index];
  return {
    node.properties,
    node.style,
    node.under,
    {node.worn.begin(), node.worn.end()}};
}

auto GUI::put(Handle document, STRING::Hot id, const Look &look) -> Status {
  Whole index = PARENTLESS;
  if (find(document, id, index) != 0) return 1;
  auto &node = STATE::documents[document].nodes[index];
  node.style = look.style;
  node.under = look.under;
  node.whole = nullptr;
  std::ranges::copy(look.worn, node.worn.begin());
  if (node.properties == look.properties) return 0;
  node.properties = look.properties;
  return mark(document, index);
}

auto GUI::restyle(
  Handle document, STRING::Hot style, STRING::Hot key, STRING::Hot value)
  -> Status {
  if (!live(document)) return 1;
  auto &styles = STATE::documents[document].styles;
  const auto found = styles.find(style);
  if (found == styles.end()) return 1;
  String *held = ::token(found->second, key);
  Properties scratch;
  if (held == nullptr || PARSE::apply(scratch, key, value) != 0) return 1;
  const String was = held->substr(String(key).size() + 1);
  if (was == value) return 0;
  *held = String(key) + ::JOIN + value;
  ::carry(document, found->first, key, was, value);
  return 0;
}

auto GUI::GET::authored(Handle document, STRING::Hot style, STRING::Hot key)
  -> STRING::Cold {
  if (!live(document)) return {};
  const auto &sheet = STATE::documents[document].sheet;
  return ::authored(sheet, style, key, sheet.size());
}

auto GUI::GET::stated(Handle document, STRING::Hot style)
  -> Vector<STRING::Cold> {
  if (!live(document)) return {};
  const auto &styles = STATE::documents[document].styles;
  const auto found = styles.find(style);
  if (found == styles.end()) return {};
  Vector<STRING::Cold> last;
  for (const String &each : found->second) {
    const String key = each.substr(0, each.find(::JOIN));
    if (String *held = ::token(last, key))
      *held = each;
    else
      last.push_back(each);
  }
  return last;
}
