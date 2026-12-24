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
#include <island/gui/backend.hpp>
#include <island/gui/gui.internal.hpp>
#include <island/gui/roster.hpp>
#include <algorithm>

namespace STATE = GUI::STATE;

namespace {

auto shown(const GUI::Document &entry, Whole index) -> Flag {
  for (auto at = index; at != GUI::PARENTLESS; at = entry.nodes[at].parent)
    if (!entry.nodes[at].live || !entry.nodes[at].properties.visible)
      return false;
  return true;
}

auto depth(const GUI::Document &entry, Whole index) -> Float {
  Float z = 0.0f;
  for (auto at = index; at != GUI::PARENTLESS; at = entry.nodes[at].parent)
    z += entry.nodes[at].properties.z;
  return z;
}

auto drawn(const GUI::Node &node) -> Flag {
  const auto &properties = node.properties;
  const Flag boxed = node.kind != "label" && node.kind != "row" &&
                     node.kind != "column" && properties.color.a > 0.0f;
  const Flag rimmed = properties.border > 0.0f && properties.edge.a > 0.0f;
  return boxed || rimmed || !properties.text.empty();
}

auto listed(GUI::Handle document, Whole index) -> GUI::Entry {
  const auto &entry = STATE::documents[document];
  const auto &node = entry.nodes[index];
  const Flag top = node.parent == GUI::PARENTLESS;
  return {
    .id = node.id,
    .kind = node.kind,
    .parent = top ? STRING::Cold{} : entry.nodes[node.parent].id,
    .style = node.style,
    .shown = ::shown(entry, index),
    .drawn = ::drawn(node),
    .depth = ::depth(entry, index),
    .origin = GUI::BACKEND::origin(document, index),
    .measured = GUI::BACKEND::measured(document, index)};
}

auto within(GUI::Handle document, Whole index, GUI::Position point) -> Flag {
  const auto corner = GUI::BACKEND::origin(document, index);
  const auto size = GUI::BACKEND::measured(document, index);
  return point.x >= corner.x && point.x < corner.x + size.w &&
         point.y >= corner.y && point.y < corner.y + size.h;
}

auto cropped(GUI::Handle document, Whole index, GUI::Position point) -> Flag {
  const auto &nodes = STATE::documents[document].nodes;
  for (auto at = nodes[index].parent; at != GUI::PARENTLESS;
       at = nodes[at].parent)
    if (nodes[at].properties.clip && !::within(document, at, point))
      return true;
  return false;
}

}  // namespace

auto GUI::GET::roster(Handle document) -> Vector<Entry> {
  Vector<Entry> found;
  if (!live(document)) return found;
  const Whole count = STATE::documents[document].nodes.size();
  for (Whole index = 0; index < count; index += 1)
    if (STATE::documents[document].nodes[index].live)
      found.push_back(::listed(document, index));
  return found;
}

auto GUI::GET::entry(Handle document, STRING::Hot id) -> Entry {
  Whole index = PARENTLESS;
  if (find(document, id, index) != 0) return {};
  return ::listed(document, index);
}

auto GUI::GET::stack(Handle document, Position point) -> Vector<Entry> {
  Vector<Entry> found;
  if (!live(document)) return found;
  const auto &nodes = STATE::documents[document].nodes;
  for (Whole index = nodes.size(); index-- > 0;)
    if (
      nodes[index].live && ::within(document, index, point) &&
      ::shown(STATE::documents[document], index) &&
      !::cropped(document, index, point))
      found.push_back(::listed(document, index));
  std::ranges::stable_sort(found, std::greater{}, &Entry::depth);
  return found;
}
