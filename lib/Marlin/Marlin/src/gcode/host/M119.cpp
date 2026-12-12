/**
 * Marlin 3D Printer Firmware
 * Copyright (c) 2019 MarlinFirmware [https://github.com/MarlinFirmware/Marlin]
 *
 * Based on Sprinter and grbl.
 * Copyright (c) 2011 Camiel Gubbels / Erik van der Zalm
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include "../gcode.h"
#include "../../module/endstops.h"
#include <feature/filament_sensor/filament_sensors_handler.hpp>

/** \addtogroup G-Codes
 * @{
 */

/**
 *### M119: Report endstop or filament sensor states <a href="https://reprap.org/wiki/G-code#M119:_Get_Endstop_Status">M119: Get Endstop Status</a>
 *
 *#### Usage
 *
 *    M119 [ F [ T<toolhead> ] ]
 *
 *#### Parameters
 *
 * - `F` - Report filament sensors instead of endstops, one line per enabled toolhead.
 * - `T` - With `F`, report only the specified zero-based physical toolhead.
 *
 * Filament sensor states are `PRESENT`, `ABSENT`, or `UNAVAILABLE`.
 *
 */
void GcodeSuite::M119() {
  if (!parser.seen('F')) {
    endstops.M119();
    return;
  }

  const auto sensor_status = [](const IFSensor *sensor) {
    const auto state = sensor ? sensor->get_state() : FilamentSensorState::Disabled;
    if (!is_fsensor_working_state(state)) {
      return "UNAVAILABLE";
    }
    return state == FilamentSensorState::HasFilament ? "PRESENT" : "ABSENT";
  };

  const auto report_toolhead = [&](PhysicalToolIndex tool) {
    SERIAL_ECHOLNPAIR("T", static_cast<int>(tool.to_raw()),
      " extruder:", sensor_status(GetExtruderFSensor(tool)),
      " side:", sensor_status(GetSideFSensor(tool)));
  };

  if (parser.seen('T')) {
    const auto index = parser.value_long();
    if (!parser.has_value() || index < 0 || index >= PhysicalToolIndex::count || parser.value_float() != index) {
      SERIAL_ERROR_MSG("M119: Invalid toolhead index");
      return;
    }
    report_toolhead(PhysicalToolIndex::from_raw(static_cast<uint8_t>(index)));
    return;
  }

  for (const auto tool : PhysicalToolIndex::all().skip_all_disabled()) {
    report_toolhead(tool);
  }
}

/** @}*/
