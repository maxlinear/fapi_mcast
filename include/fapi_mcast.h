/******************************************************************************

  Copyright © 2020-2023 MaxLinear, Inc.
  Copyright (c) 2014, 2015
  Lantiq Beteiligungs-GmbH & Co. KG

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/

#ifndef _FAPI_MCAST_H
#define _FAPI_MCAST_H

/*! \file fapi_mcast.h
    \brief This File contains the constants, enumerations, related data
           structures and API for using the functionality provided by
           Multicast FAPI
*/

/* header files*/
#include <linux/if_ether.h>
#include <linux/ioctl.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdlib.h>
#include <stdint.h>
#include <net/if.h>
#include <safeclib/safe_str_lib.h>

/** \defgroup FAPI_MCAST_GENERAL General
*   @ingroup FAPI_MCAST
    \brief It defines macros, enumerations and structures used in mcast.
           It also provides a set of API for general configuration like
           init/uninit.
*/

/** \defgroup FAPI_MCAST_HELPER Helper
*   @ingroup FAPI_MCAST
    \brief Multicast Helper - it provides a set of API to configure multicast
           helper like ADD/UPDATE/GET/DEL entry in MC-Helper module.
*/

/** \addtogroup FAPI_MCAST_GENERAL */
/* @{ */

/*! \def FAPI_SUCCESS
	\brief  FAPI_SUCCESS return value
*/
#define FAPI_SUCCESS (0)

/*! \def FAPI_FAILURE
	\brief  FAPI_FAILURE return value
*/
#define FAPI_FAILURE (-1)

/*!
    \brief enumerations for protocol types : IPV4, IPV6 and INVALID
*/
typedef enum {
	IPV4 = 0,			/*!< IPv4 type */
	IPV6 = 1,			/*!< IPv6 type */
	INVALID				/*!< Invalid type */
} ptype_t;

/*!
  \brief Structure describing IP Address type
*/
typedef struct {
	ptype_t type;			/*!< IP type */
	union {
		struct in_addr ip4;	/*!< IPv4 Address */
		struct in6_addr ip6;	/*!< IPv6 Address */
	} addr;
} ipaddr_t;

/*!
    \brief Bit definitions for IOCTL flags
*/
#define MCH_F_EVENT		(1UL << 0)	/*!< From event */

/*!
    \brief Structure describing multicast membership configuration
*/
typedef struct {
	char intfName[IFNAMSIZ];	/*!< LAN/WLAN member interface name */
	char rxIntfName[IFNAMSIZ];	/*!< Stream RX interface name */
	ipaddr_t groupIP;		/*!< Destination IP (GA) - IPV4 or IPV6 */
	ipaddr_t srcIP;			/*!< Source IP - IPV4 or IPV6 (optional) */
	uint32_t proto;			/*!< Protocol number */
	uint32_t sPort;			/*!< Source port */
	uint32_t dPort;			/*!< Destination port */
	uint8_t macaddr[ETH_ALEN];	/*!< LAN/WLAN host MAC address */
	uint32_t flags;			/*!< Flags for event or control flow */
	uint32_t mem_interval;		/*!< Multicast membership interval */
} MCAST_MEMBER_t;

/*! \brief This FAPI perform initilization i.e it insmod mcast_helper and create/dev/mcast device.
        \return FAPI_SUCCESS / FAPI_FAILURE
*/
extern int fapi_mch_init(void);

/*! \brief This FAPI perform uninitilization i.e it rmmod mcast_helper.
        \return FAPI_SUCCESS / FAPI_FAILURE
*/
extern int fapi_mch_uninit(void);
/* @} */

/** \addtogroup FAPI_MCAST_HELPER */
/* @{ */
/*! \brief This FAPI perform ADD i.e it informs MC-Helper module about new Join request received by mcastd.
        \param[in] Structure containing multicast membership configuration
        \return FAPI_SUCCESS / FAPI_FAILURE
*/
extern int fapi_mch_add_entry(MCAST_MEMBER_t *mch_mem);

/*! \brief This FAPI perform Update i.e it informs MC-Helper module about Join request for already playing group is received by mcastd.
        \param[in] Structure containing multicast membership configuration
        \return FAPI_SUCCESS / FAPI_FAILURE
*/
extern int fapi_mch_update_entry(MCAST_MEMBER_t *mch_mem);

/*! \brief This FAPI perform Get Lan server entry i.e it gets the LAN server entry from MC-Helper module about stream playing group forwarded by bridge.
        \param[in] Structure containing multicast membership configuration
        \return FAPI_SUCCESS / FAPI_FAILURE
*/
extern int fapi_mch_get_lanserver(MCAST_MEMBER_t *mch_mem);

/*! \brief This FAPI perform DELETE i.e it informs MC-Helper module about Leave request received by mcastd.
        \param[in] Structure containing multicast membership configuration
        \return FAPI_SUCCESS / FAPI_FAILURE
*/
extern int fapi_mch_del_entry(MCAST_MEMBER_t *mch_mem);
/* @} */

#endif /* _FAPI_MCAST_H */
