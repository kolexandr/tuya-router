include $(TOPDIR)/rules.mk

PKG_NAME := tuyad
PKG_RELEASE := 1
PKG_VERSION := 1.0.0

include $(INCLUDE_DIR)/package.mk

TARGET_CFLAGS += -I$(STAGING_DIR)/usr/include/tuya

define Package/tuyad
	CATEGORY:=Network
	TITLE:=Tuya Daemon
	DEPENDS:=+libubus +libjson-c +libtuya-iot-core-sdk +libuci
endef

define Package/tuyad/description
	Daemon for sending metrics to Tuya's cloud
endef

define Package/tuyad/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/tuyad $(1)/usr/bin
	
	$(INSTALL_DIR) $(1)/etc/config
	$(INSTALL_CONF) files/tuyad.config $(1)/etc/config/tuyad

	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) files/tuyad.init $(1)/etc/init.d/tuyad
endef

$(eval $(call BuildPackage,tuyad))