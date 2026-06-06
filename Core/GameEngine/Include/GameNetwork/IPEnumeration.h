/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// IPEnumeration.h ///////////////////////////////////////////////////////////////
// Class for enumerating IP addresses
// Author: Matthew D. Campbell, October 2001

#pragma once

#include "GameNetwork/Transport.h"

/**
 * IP wrapper class.
 */
class EnumeratedIP : public MemoryPoolObject
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(EnumeratedIP, "EnumeratedIP")
public:
	// GeneralsX @bugfix #86 Track the interface netmask so LAN discovery can use a
	// subnet-directed broadcast instead of the global 255.255.255.255 broadcast.
	// All addresses here (m_IP, m_netmask, m_directedBroadcast) are stored in HOST
	// byte order, matching AssembleIp() and the host-byte-order convention used by
	// Transport/UDP. The directed broadcast defaults to INADDR_BROADCAST so that when
	// no netmask is known (e.g. Win32 hostname path) behavior does not regress.
	EnumeratedIP()
	{
		m_IPstring = "";
		m_next = nullptr;
		m_IP = 0;
		m_netmask = 0;
		m_directedBroadcast = INADDR_BROADCAST;
	}

	// Access functions
	AsciiString getIPstring() { return m_IPstring; }
	void setIPstring( AsciiString name ) { m_IPstring = name; }
	UnsignedInt getIP() { return m_IP; }
	void setIP( UnsignedInt IP ) { m_IP = IP; }
	UnsignedInt getNetmask() { return m_netmask; }
	void setNetmask( UnsignedInt netmask ) { m_netmask = netmask; }
	UnsignedInt getDirectedBroadcast() { return m_directedBroadcast; }
	void setDirectedBroadcast( UnsignedInt directedBroadcast ) { m_directedBroadcast = directedBroadcast; }
	EnumeratedIP *getNext() { return m_next; }
	void setNext( EnumeratedIP *next ) { m_next = next; }

protected:
	AsciiString m_IPstring;
	UnsignedInt m_IP;
	UnsignedInt m_netmask;			///< Interface subnet mask (host byte order), 0 if unknown
	UnsignedInt m_directedBroadcast;	///< Subnet-directed broadcast (host byte order); INADDR_BROADCAST if unknown
	EnumeratedIP *m_next;
};
EMPTY_DTOR(EnumeratedIP)


/**
 * The IPEnumeration class is used to obtain a list of IP addresses on the
 * local machine.
 */
class IPEnumeration
{
public:

	IPEnumeration();
	~IPEnumeration();

	EnumeratedIP * getAddresses();		///< Return a linked list of local IP addresses
	AsciiString getMachineName();			///< Return the Network Neighborhood machine name

protected:
	// GeneralsX @bugfix #86 netmask is in host byte order (0 == unknown). When known, the
	// per-interface subnet-directed broadcast is derived and stored on the EnumeratedIP.
	void addNewIP( UnsignedByte a, UnsignedByte b, UnsignedByte c, UnsignedByte d, UnsignedInt netmask = 0 );

	EnumeratedIP *m_IPlist;
	Bool m_isWinsockInitialized;
};
