/*
  This file is part of the WiFiNINA library.
  Copyright (c) 2018 Arduino SA. All rights reserved.

  This library is free software; you can redistribute it and/or
  modify it under the terms of the GNU Lesser General Public
  License as published by the Free Software Foundation; either
  version 2.1 of the License, or (at your option) any later version.

  This library is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
  Lesser General Public License for more details.

  You should have received a copy of the GNU Lesser General Public
  License along with this library; if not, write to the Free Software
  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA

  Modified 2026 for the MKR Vidor 4000 fast data path (vidor-wifinina-fast); see README.md.
*/

#ifndef WiFiNINA_h
#define WiFiNINA_h

#include "WiFi.h"

// MKR Vidor 4000 fast data path (see README.md): set to false for the stock driver behaviour.
extern bool vidor_fast;
extern uint32_t vidor_rx_errors;

#endif
