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
#include <array>

#include <mbedtls/base64.h>
#include <mbedtls/md.h>
#include <mbedtls/pk.h>

#include <network/seal.hpp>

namespace NETWORK::SEAL {
namespace {
constexpr Whole LENGTH = 32;
constexpr Whole BITS = 3072;
constexpr STRING::Hot DIGITS = "0123456789abcdef";
constexpr Whole NIBBLE = 4;
constexpr Whole LOW = 0xf;
constexpr STRING::Hot BLANKS = " \r\n";
using Sum = std::array<unsigned char, LENGTH>;

auto raw(const String &text) -> const unsigned char * {
  return reinterpret_cast<const unsigned char *>(text.data());
}

auto summed(const String &text, Sum &sum) -> Flag {
  const auto *kind = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
  return mbedtls_md(kind, raw(text), text.size(), sum.data()) == 0;
}

auto decoded(const String &text) -> String {
  if (text.find_first_of(BLANKS) != String::npos) return {};
  String bytes(text.size(), '\0');
  size_t size = 0;
  auto *seat = reinterpret_cast<unsigned char *>(bytes.data());
  if (
    mbedtls_base64_decode(seat, bytes.size(), &size, raw(text), text.size()) !=
    0)
    return {};
  bytes.resize(size);
  return bytes;
}

auto read(mbedtls_pk_context &context, const String &key) -> Flag {
  return mbedtls_pk_parse_public_key(&context, raw(key), key.size()) == 0 &&
         mbedtls_pk_get_type(&context) == MBEDTLS_PK_RSA &&
         mbedtls_pk_get_bitlen(&context) >= BITS;
}
}  // namespace

auto digest(const String &text) -> String {
  Sum sum{};
  if (!summed(text, sum)) return {};
  String digits;
  for (const Whole byte : sum)
    (digits += DIGITS[byte >> NIBBLE]) += DIGITS[byte & LOW];
  return digits;
}

auto genuine(const String &text, const String &signature, const String &key)
  -> Flag {
  const String mark = decoded(signature);
  Sum sum{};
  if (mark.empty() || !summed(text, sum)) return false;
  mbedtls_pk_context context;
  mbedtls_pk_init(&context);
  const Flag good =
    read(context, decoded(key)) && mbedtls_pk_verify(
                                     &context, MBEDTLS_MD_SHA256, sum.data(),
                                     sum.size(), raw(mark), mark.size()) == 0;
  mbedtls_pk_free(&context);
  return good;
}
}  // namespace NETWORK::SEAL
