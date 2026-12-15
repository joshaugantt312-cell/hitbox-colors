#include "hc_compat.hpp"

#include <Geode/Geode.hpp>
#include <nlohmann/json.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace {
  using RegFn = bool (*)(std::span<unsigned char const>, mh::Delegate*);
}

bool hc_registerTabBytes(void* fn, std::string const& json, mh::Delegate* d) {
  if (!fn) return false;
  auto reg = reinterpret_cast<RegFn>(fn);

  auto attempt = [&](char const* format, std::vector<std::uint8_t> const& bytes) {
    bool ok = false;
    try {
      ok = reg(std::span<unsigned char const>(bytes.data(), bytes.size()), d);
    } catch (...) {
      ok = false;
    }
    geode::log::info("mh: registerTab as {} -> {}", format, ok ? "accepted" : "rejected");
    return ok;
  };

  if (attempt("JSON text", std::vector<std::uint8_t>(json.begin(), json.end()))) return true;

  auto j = nlohmann::json::parse(json, nullptr, false);
  if (j.is_discarded()) return false;
  if (attempt("CBOR", nlohmann::json::to_cbor(j))) return true;
  if (attempt("MessagePack", nlohmann::json::to_msgpack(j))) return true;
  if (j.is_object() && attempt("BSON", nlohmann::json::to_bson(j))) return true;
  return false;
}
