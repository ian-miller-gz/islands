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
#include <iostream>
#include <network/seal.hpp>

namespace {
constexpr int USAGE = 2;
constexpr Whole SIZE = 4000000;
constexpr Whole GROUP = 4;
const String TEXT = "serial: 1\nislands-goop/stable: 0.1.3\n";
const String ROW = "islands-goop/0.1.3/name: Goop\n";

String folder;

struct Case {
  STRING::Hot name;
  String text, mark, key;
  Flag genuine = false;
};

auto check(STRING::Hot name, Flag right) -> Status {
  std::cout << (right ? "PASS " : "FAIL ") << name << std::endl;
  return right ? 0 : 1;
}

auto lengthy() -> String {
  String text;
  while (text.size() < SIZE) text += ROW;
  text.resize(SIZE);
  return text;
}

auto cut(const String &text) -> String {
  return text.substr(0, text.size() - GROUP);
}

auto sums() -> Status {
  const std::pair<String, STRING::Hot> known[] = {
    {"", "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"},
    {"abc", "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"},
    {{'\0', '\xff', '\n'},
     "712450d3c4a79eea9509e75dc1dacdeff58034df538536cfae2da882bd8a0c50"},
    {lengthy(),
     "581339e3532aff5dd2c13947aa82bd92a9f4beec768c081bce79f2fa470e08ac"}};
  Status status = 0;
  for (const auto &[text, sum] : known)
    status |= check("a known sum", NETWORK::SEAL::digest(text) == sum);
  return status;
}

auto judged(const Vector<Case> &cases) -> Status {
  Status status = 0;
  for (const auto &[name, text, mark, key, genuine] : cases)
    status |= check(name, NETWORK::SEAL::genuine(text, mark, key) == genuine);
  return status;
}

auto file(const String &name) -> String {
  const auto bytes = IO::read(folder + "/" + name);
  return {bytes.begin(), bytes.end()};
}

auto texts() -> Status {
  const String key = file("key"), list = lengthy();
  const String mark = file("list.mark"), far = file("long.mark");
  return judged(
    {{"a genuine text", TEXT, mark, key, true},
     {"a genuine long text", list, far, key, true},
     {"a changed text", "S" + TEXT.substr(1), mark, key},
     {"a text cut short", cut(TEXT), mark, key},
     {"no text", "", mark, key},
     {"a long text changed", cut(list) + "Goop", far, key},
     {"no signature", TEXT, "", key},
     {"a signature cut short", TEXT, cut(mark), key},
     {"a longer signature", TEXT, mark + mark, key},
     {"the signature of another text", TEXT, far, key},
     {"a signature that is no base64", TEXT, "*" + mark, key},
     {"a signature with a space behind it", TEXT, mark + " ", key},
     {"a signature with a line end in it", TEXT,
      mark.substr(0, GROUP) + "\n" + mark.substr(GROUP), key}});
}

auto keys() -> Status {
  const String key = file("key"), mark = file("list.mark");
  return judged(
    {{"another key", TEXT, mark, file("stranger")},
     {"no key", TEXT, mark, ""},
     {"a key cut short", TEXT, mark, cut(key)},
     {"a key that is no base64", TEXT, mark, "*" + key},
     {"a key of 2048 bits", TEXT, file("short.mark"), file("short")},
     {"nothing at all", "", "", ""}});
}

auto sealed() -> Status { return sums() | texts() | keys(); }

auto dark() -> Status {
  return check("no sum", NETWORK::SEAL::digest(TEXT).empty()) |
         judged({{"nothing genuine", TEXT, file("list.mark"), file("key")}});
}

const Map<String, Status (*)()> ARMS = {{"sealed", &sealed}, {"dark", &dark}};
}  // namespace

auto main(int count, char **words) -> int {
  const auto arm = count == 3 ? ARMS.find(words[1]) : ARMS.end();
  if (arm != ARMS.end()) {
    folder = words[2];
    return arm->second();
  }
  std::cerr << "usage: seal.out sealed|dark <folder>\n";
  return USAGE;
}
