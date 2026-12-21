/* Copyright 2026 ETF2L Contributors, davenonymous
 *
 * The IANA zone of a Windows time zone, from CLDR's table: what the local
 * zone of a Windows server is read as. */
#ifndef GETOPT_CORE_WINDOWS_ZONES_H
#define GETOPT_CORE_WINDOWS_ZONES_H

#include <optional>
#include <string>
#include <string_view>

namespace smgetopt::temporal {

/* The IANA zone of the Windows zone with the key name windowsName
 * ("W. Europe Standard Time" -> "Europe/Berlin"), or nothing for a name
 * CLDR does not know. */
std::optional<std::string> IanaZoneOfWindowsZone(std::string_view windowsName);

} // namespace smgetopt::temporal

#endif
