include $(TOPDIR)/rules.mk

PKG_NAME:=libtuya-iot-core-sdk
PKG_RELEASE:=1
PKG_VERSION:=1.0.0
PKG_SOURCE_PROTO:=git
PKG_SOURCE_URL:=https://github.com/tuya/tuya-iot-core-sdk
PKG_SOURCE_VERSION:=0208bad


include $(INCLUDE_DIR)/package.mk

CMAKE_BINARY_SUBDIR := build

include $(INCLUDE_DIR)/cmake.mk


CMAKE_OPTIONS += -DCMAKE_POSITION_INDEPENDENT_CODE=ON 

define Package/libtuya-iot-core-sdk
	CATEGORY:=SDK for tuya MQTT layer
	TITLE:=tuya-iot-core-sdk
endef

define Package/libtuya-iot-core-sdk/description
	Tuya SDK client for sending data to Tuya's cloud
endef


define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/lib $(1)/usr/include/tuya
	$(CP) $(PKG_BUILD_DIR)/build/lib/*.so $(1)/usr/lib/
# 	$(CP) $(PKG_BUILD_DIR)/include/* $(1)/usr/include/tuya/
#	$(CP) $(PKG_BUILD_DIR)/interface/* $(1)/usr/include/tuya/
# 	$(CP) $(PKG_BUILD_DIR)/utils/*.h $(1)/usr/include/tuya/
endef

define Package/libtuya-iot-core-sdk/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/build/lib/*.so $(1)/usr/lib

endef

$(eval $(call BuildPackage,libtuya-iot-core-sdk))
