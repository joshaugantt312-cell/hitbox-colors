#pragma once
// Mega Hack 9.3 changed registerTab to take raw bytes; this tries the tab JSON
// as plain text first, then as CBOR / MessagePack / BSON, and logs which one worked.
#include <string>
namespace mh { struct Delegate; }
bool hc_registerTabBytes(void* fn, std::string const& json, mh::Delegate* d);
