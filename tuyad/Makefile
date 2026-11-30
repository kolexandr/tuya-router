include $(TOPDIR)/rules.mk

PKG_NAME := tuyad
PKG_RELEASE := 1
PKG_VERSION := 1.0.0

include $(INCLUDE_DIR)/package.mk

TARGET_CFLAGS += -I$(STAGING_DIR)/usr/include/tuya
# TARGET_LDFLAGS += -llink_core

define Package/tuyad
	CATEGORY:=Daemon
	TITLE:=tuyad
	DEPENDS:=+libubus +libm +libjson-c +libtuya-iot-core-sdk
endef

define Package/tuyad/description
	Daemon for sending metrics to Tuya's cloud
endef

define Package/tuyad/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/tuyad $(1)/usr/bin
endef

$(eval $(call BuildPackage,tuyad))