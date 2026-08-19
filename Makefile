##################################################################################
#                                                                                #
#       Copyright © 2020-2023 MaxLinear, Inc.                                    #
#                                                                                #
#  For licensing information, see the file 'LICENSE' in the root folder of       #
#  this software module.                                                         #
##################################################################################

PKG_NAME:=libmcastfapi
#PKG_VERSION:=$(shell cat VERSION)

bins := libmcastfapi.so

libmcastfapi.so_sources := $(wildcard *.c)
libmcastfapi.so_cflags := -I./include/ -I$(STAGING_DIR)/usr/include/
libmcastfapi.so_ldflags := -L$(STAGING_DIR)/usr/lib/ -L$(STAGING_DIR)/usr/lib/ -lsafec

include make.inc
