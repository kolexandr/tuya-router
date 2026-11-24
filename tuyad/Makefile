include $(TOPDIR)/rules.mk

PKG_NAME := tuyad
PKG_RELEASE := 1
PKG_VERSION := 1.0.0

include $(INCLUDE_DIR)/package.mk

define Package/tuyad
	CATEGORY:=Daemon
	TITLE:=tuyad
	DEPENDS:=+libubus 
endef
# +cJSON

define Package/tuyad/description
	Daemon for sending metrics to Tuya's cloud
endef

define Package/tuyad/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/tuyad $(1)/usr/bin
endef

$(eval $(call BuildPackage,tuyad))