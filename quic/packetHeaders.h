/**
 * QUIC Headers as defined in RFC 8999: https://datatracker.ietf.org/doc/html/rfc8999#version
 */

#pragma once
#include <cstddef>
#include <vector>
using std::byte;

/** QUIC Long Packet Header Definition */
struct LongPacketHeader {
    bool form = true; // 1 bit allocation for the form - 1 is long form
    byte versionSpecific[2]; // 2 byte (specifically 7 bits) for version specific data
    byte version[4]; // 4 bytes for version data
    byte destinationConnectionIdLength[2]; // 2 bytes for the length of the following destination connection id
    byte *destinationConnectionId; // variable length up to 255 bytes for the destination connection id
    byte sourceConnectionIdLength[2]; // 2 bytes for the length of the following source connection id
    byte *sourceConnectionId; // variable length up to 255 bytes for the source connection id
    std::vector<byte> payload; // packet payload
};

/** QUIC Short Packet Header Definition */
struct ShortPacketHeader {
    bool form = false; // 1 bit allocation for the form - 0 is short form
    byte versionSpecific[2]; // 2 byte (specifically 7 bits) for version specific data
    byte *destinationConnectionId; // variable length, unconstrained destination connection id
    std::vector<byte> payload; // packet payload;
};