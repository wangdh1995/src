/*
 * gptp_types.h
 *
 *  Created on: 2024��9��3��
 *      Author: 13723
 */

#ifndef GPTP_TYPES_H_
#define GPTP_TYPES_H_

#include "nic_platform.h"

/**
 * @brief Macro which defines Clock Identity Length.
 */
#define CLOCK_IDENTITY_LENGTH	  8

typedef uint8_t ClockIdentity[CLOCK_IDENTITY_LENGTH];

/**
 * @brief Primitive data types specifications for IEEE 802.1AS.
 * All non-primitive data types are derived from the primitive types, signed integers are
 * represented as two's complement form.
 * @verbatim See the following Table@endverbatim
 * Data Types   |         Definition
 * ----------   | ----------------------------------------------
 * EnumerationN | N-bit enumerated value
 * UIntegerN    | N-bit unsigned integer
 * Nibble       | 4-bit field not interpreted as a number
 * Octet	| 8-bit field not interpreted as a number
 * OctetN	| N-octet fiels not interpreted as a number
 * Double 	| Double precision (64-bit) floating-point vlaue
 */

typedef uint8_t Nibble;
typedef uint8_t Octet;
typedef uint8_t Octet2[2];
typedef uint8_t Octet3[3];
typedef uint8_t Octet4[4];
typedef uint8_t Enumeration2;
typedef uint8_t Enumeration4;
typedef uint8_t Enumeration8;
typedef uint16_t Enumeration16;
typedef uint32_t Enumeration24;
typedef uint8_t UInteger4;

/**
 * @brief The portIdentity identifies a port of a time-aware system.
 * @note ClockIdentity is a array of unsigned char which is used to identify time-aware system.
 */
typedef struct PortIdentity {
	ClockIdentity clockIdentity;
	uint16_t portNumber;
} PortIdentity;


/**
 * @brief The ScaledNs type represents signed values of time and time
 * interval in units of 2e-16 ns.
 */
typedef struct ScaledNs {
	uint16_t subns;
	int64_t nsec;
	int16_t nsecMsb;
} ScaledNs;

/**
 * @brief The ScaledNs type represents unsigned values of time and
 * time interval in units of 2^-16 ns.
 * @code
 * //2.5 ns expressed as below
 * 0x0000 0000 0000 0000 0002 8000
 * @endcode
 *
 */
typedef struct UScaledNs {
	uint16_t subns;
	uint64_t nsec;
	uint16_t nsecMsb;
} UScaledNs;

/*
 * @brief The TimeInterval type represents time intervals, in units of 2^-16 ns
 * @verbatim Example to express ns@endverbatim
 * @code
 * //2.5 ns expressed as below
 * 0x0000 0000 0002 8000
 * @endcode
 *
 */
typedef struct TimeInterval {
	int64_t scaledNanoseconds;
} TimeInterval;




/**
 * @breif the type of source of time used by a ClockMaster(802.1AS, 8.6.2.7 timeSource)
 */
typedef enum {
        ATOMIC_CLOCK         = 0x10,
        GPS                  = 0x20,
        TERRESTRIAL_RADIO    = 0x30,
        PTP                  = 0x40,
        NTP                  = 0x50,
        HAND_SET             = 0x60,
        OTHER                = 0x90,
        INTERNAL_OSCILLATOR  = 0xA0,
} TimeSource;

// 14.8.3 portState, (from IEEE 1588 Table-8)
/**
 * @brief value of the port state (802.1AS 14.8.3 portState)
 */
typedef enum {
	DisabledPort = 3,
	MasterPort = 6,
	PassivePort = 7,
	SlavePort = 9,
} PTPPortState;
typedef enum {
	Master = 1,
	BKMaster = 2,
	Slave= 0,
} PTPROLE;


#endif /* GPTP_TYPES_H_ */
