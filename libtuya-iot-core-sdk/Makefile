include $(TOPDIR)/rules.mk

PKG_NAME:=libtuya-iot-core-sdk
PKG_RELEASE:=1
PKG_VERSION:=1.0.0
PKG_SOURCE_PROTO:=git
PKG_SOURCE_URL:=https://github.com/tuya/tuya-iot-core-sdk
PKG_SOURCE_VERSION:=0208bad

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/cmake.mk

define Package/libtuya-iot-core-sdk
	CATEGORY:=SDK for tuya MQTT layer
	TITLE:=tuya-iot-core-sdk
endef

define Package/libtuya-iot-core-sdk/description
	Tuya SDK client for sending data to Tuya's cloud
endef

define Build/Configure
	mkdir -p $(PKG_BUILD_DIR)/build
	cd $(PKG_BUILD_DIR)/build && cmake \
		-DCMAKE_SYSTEM_NAME=Linux \
		-DCMAKE_SYSTEM_PROCESSOR=arm \
		-DCMAKE_C_COMPILER="$(TARGET_CC)" \
		-DCMAKE_CXX_COMPILER="$(TARGET_CXX)" \
		-DCMAKE_C_FLAGS="$(TARGET_CFLAGS)" \
		-DCMAKE_CXX_FLAGS="$(TARGET_CXXFLAGS)" \
		-DCMAKE_EXE_LINKER_FLAGS="$(TARGET_LDFLAGS)" \
		-DCMAKE_SHARED_LINKER_FLAGS="$(TARGET_LDFLAGS)" \
		-DCMAKE_BUILD_TYPE=Release \
		-DCMAKE_INSTALL_PREFIX=/usr \
		..
endef

define Build/Compile
	$(MAKE) -C $(PKG_BUILD_DIR)/build
endef

define Package/libtuya-iot-core-sdk/InstallDev
	$(INSTALL_DIR) $(1)/usr/lib $(1)/usr/include/tuya
	$(INSTALL_DATA) $(PKG_BUILD_DIR)/libtuya-iot-core-sdk.so $(1)/usr/lib/
	$(CP) $(PKG_BUILD_DIR)/include/* $(1)/usr/include/tuya
endef

define Package/libtuya-iot-core-sdk/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(INSTALL_DATA) $(1)/lib/libtuya-sdk.so $(1)/usr/lib
endef

$(eval $(call BuildPackage,libtuya-iot-core-sdk))
