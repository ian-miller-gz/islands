#pragma region COPYRIGHT
/* ===========================================================================
 * (C) Copyright 2025 - Islands-Engine - Ian Miller, Intermodal Software LLC *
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
#pragma once
#include <island/gui/gui.internal.hpp>
#include <island/gui/sac.selection.hpp>
#include <island/input.hpp>

namespace GUI {

constexpr Float THRESHOLD = 3.0f;

constexpr Float REACH = 200.0f;

constexpr Float GRASP = 16.0f;

void point(Handle document, Float x, Float y, Flag inside, Flag down);

void record(Document &entry, Whole index, Event::Kind kind);

void record(Document &entry, const INPUT::KEYS::Event &event);

void grab(Document &entry, Whole hit, Float x, Float y);

void navigate();
void select(Handle document, Document &entry, Whole hit);
auto spin(Handle document, Float wheel) -> Flag;
void bank();

auto fits(Handle document, Whole node) -> Whole;

void conceal(Handle document, Whole list);
void compose(Handle document, Whole list, const String &row);

void hoist(Handle document, Whole list);

auto haul(Handle document, Document &entry, Whole hit, Float x, Float y)
  -> Flag;
void haul(Handle document, Document &entry, Float y);

auto type(Handle document, Whole index, const INPUT::KEYS::Event &event)
  -> Flag;
void seat(Handle document, Document &entry, Whole hit);

auto typeable(const Node &node) -> Flag;

void land(Handle document, Document &entry, Whole index, Float x);
void choose(Handle document, Document &entry, Whole index);
void trace(Handle document, Document &entry, Float x);

void accept(Handle document, Document &entry, Whole index, Float x, Float y);
auto regrabbed(Document &entry, Whole index, Float x, Float y) -> Flag;
void leave(Handle document, Document &entry, Whole hit);

auto ring(const Document &entry, Whole index) -> Whole;

auto shown(const Document &entry, Whole index) -> Flag;

auto steered(const Document &entry) -> Whole;

auto inside(const Document &entry, Whole index) -> Flag;

auto stop(const Document &entry, Whole index) -> Flag;

void lapse(Handle document);
void lapse();

void strike(Handle document, Document &entry, Whole hit);

auto tab(Handle document, const INPUT::KEYS::Event &event) -> Flag;

auto meant(const Document &entry, const INPUT::KEYS::Event &event)
  -> INPUT::KEYS::Event;

auto reach(Handle document, Whole index, const INPUT::KEYS::Event &event)
  -> Flag;

auto shut(Handle document, Document &entry, const INPUT::KEYS::Event &event)
  -> Flag;

auto doubles(Pointer &aim, Whole index, Whole row) -> Flag;

auto flagged(const Properties &properties) -> Flag;
void turn(Handle document, Document &entry, Whole index, Float value);
void drag(Handle document, Document &entry, Float x, Float y);

constexpr Float FINE = 10.0f;

auto spin(Handle document, Document &entry, Whole index, Float x, Float y)
  -> Flag;

auto quantize(
  const Properties &properties, const INPUT::Chord &chord, Float value)
  -> Float;

void fill(Handle document, Document &entry, Whole index, Float x);

auto cancel(Handle document, Document &entry, const INPUT::KEYS::Event &event)
  -> Flag;
auto flip(Handle document, Document &entry, Whole hit) -> Flag;
void restore(Handle document, Document &entry, Whole hit);
void doubled(Handle document, Document &entry, Whole hit);
auto nudge(Handle document, Whole index, const INPUT::KEYS::Event &event)
  -> Flag;

auto turn(
  Handle document, Document &entry, Whole index,
  const INPUT::KEYS::Event &event) -> Flag;

auto step(const Properties &properties) -> Float;

auto nudge(Handle document, Float wheel, Flag control, Flag shift) -> Flag;

void dwell(Pointer &pointer, Whole hit);

void roll(Handle document, Float wheel, Flag control, Flag shift);

void shift(Handle document, Document &entry, Float x, Float y);
void sweep(Handle document, Float x, Float y, Flag down);

void slide(Handle document, Document &entry, Float x, Float y);
void moor(Handle document, Document &entry);

void carry(Handle document, Document &entry, Whole index, Flag on);
auto carried() -> Flag;

void crank(Handle document, Float wheel, Flag control, Flag shift);

void stamp(Handle document, Document &entry, Whole hit, Float x, Float y);

void stroke(Handle document, Document &entry, Float x, Float y);
auto aboard(
  Handle document, const Document &entry, Whole deck, Float x, Float y)
  -> Position;
auto rest(Handle document, const INPUT::Pointer &hand) -> Flag;

auto stirred(const INPUT::Pointer &hand) -> Flag;

namespace NGA {
auto selectable(const Document &entry, Whole index) -> Flag;
void select(
  Handle document, Document &entry, Whole deck, const Vector<Whole> &picks);
void select(Handle document, Document &entry, Whole hit);
}  // namespace NGA

auto decked(Handle document, const Document &entry, Float x, Float y) -> Whole;

auto covered(
  Handle document, const Document &entry, Whole index, Float x, Float y)
  -> Flag;
auto boxed(Handle document, const Document &entry, Whole deck, Float x, Float y)
  -> Whole;
auto under(Handle document, const Document &entry, Float x, Float y) -> Whole;

auto taken(const Document &entry, Whole hit, Whole deck) -> Flag;
void spread(Document &entry, Float x, Float y);
void gather(Handle document, Document &entry);

auto roam(Handle document, const INPUT::KEYS::Event &event) -> Flag;

auto fold(const Document &entry, Float &x, Float &y) -> Flag;

struct Plate {
  Position at;
  Extent span;
};
auto whole(Handle document, const Document &entry, Whole grip) -> Plate;
auto roaming(Handle document) -> Whole;

void hitch(Handle document, Document &entry, Whole hit, Float x, Float y);
void trail(Handle document, Document &entry, Float x, Float y);
void fasten(Handle document, Document &entry, Whole hit);

auto snap(Handle document, const Document &entry) -> Whole;

auto wires(const Document &entry, Whole index) -> Flag;

auto aim(Handle document, const Document &entry, Whole hit, Float x, Float y)
  -> Whole;

#if SR_SAC == SR_NONE
inline void tend() {}
#else
void tend();
#endif
auto budget(Float width, Float step) -> Whole;
auto cells(const String &text) -> Whole;
auto cut(const String &text, Whole budget) -> String;

auto spanned(
  Handle document, const Document &entry, Whole deck, Float x, Float y) -> Flag;
void sever(Handle document, Document &entry, Float x, Float y);

void shape();

auto veiled(const Document &entry, Whole hit) -> Flag;

struct Landed {
  Float x = 0.0f;
  Float y = 0.0f;
  Flag inside = false;
};

auto land(const Document &entry, Extent extent, Float x, Float y) -> Landed;

struct Owners {
  Handle release = NONE;
  Handle press = NONE;
};

auto owners(const INPUT::Pointer &hand) -> Owners;

inline auto owns(Handle owner, Handle document) -> Flag {
  return owner == NONE || owner == document;
}

auto share(const INPUT::Pointer &hand, Owners owners, Handle document)
  -> INPUT::Pointer;

}  // namespace GUI
