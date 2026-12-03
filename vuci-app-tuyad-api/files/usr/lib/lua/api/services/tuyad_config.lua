local ConfigService = require("api/ConfigService")

local Tuyad = ConfigService:new({
	delete = false,
	create = false
})

local ConfigTuyad = Tuyad:section(
	"tuyad",
	"tuyad"
)

ConfigTuyad:make_primary()


local opt_product_id = ConfigTuyad:option("product_id")
	opt_product_id.cfg_require = true
	opt_product_id.maxlength = 100
	opt_product_id.minlength = 5


local opt_device_id = ConfigTuyad:option("device_id")
	opt_device_id.cfg_require = true
	opt_device_id.maxlength = 100
	opt_device_id.minlength = 5

local opt_device_secret = ConfigTuyad:option("device_secret")
	opt_device_secret.cfg_require = true
	opt_device_secret.maxlength = 100
	opt_device_secret.minlength = 5

local opt_enable = ConfigTuyad:option("enable")
	opt_enable.cfg_require = true;
	function opt_enable:validate(value)
		return self.dt.irange(0, 1)
	end

return Tuyad