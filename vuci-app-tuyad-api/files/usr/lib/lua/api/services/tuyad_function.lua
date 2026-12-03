local FunctionService = require("api/FunctionService")
local ubus = require("ubus")

local Tuyad = FunctionService:new()

-- GET /api/tuyad_f/status
function Tuyad:GET_TYPE_status()
	local connection = ubus.connect()


	if not connection then
		self:add_critical_error(100, "Unable to configure ubus")
		self:ResponseOK({})
	end

	local response = connection:call("service", "list", {
		name = "tuyad",
		verbose = true
	})

	connection:close()

	if not response then
		self:add_critical_error(100, "Failed to get response from ubus")
		self:ResponseOK({})
	end

	local running = false
	local pid = nil

	local service = response.tuyad

	if service and service.instances then
		for _, instance in pairs(service.instances) do
			if instance.running then
				running = true
				pid = instance.pid
				break
			end
		end
	end

	return self:ResponseOK({running = running, pid = pid})
end

function Tuyad:StartAction()
	local status = os.execute("/etc/init.d/tuyad start")

	if status ~= true or status ~= 1 then
		self:add_error(100, "Failed to start daemon", "tuyad")
		return self:ResponseOK({})
	end

	return self:ResponseOK({result = "Tuya daemon has beens started successfully"})
end

-- POST /api/tuyad_f/actions/start
local start_action = Tuyad:action("start", Tuyad.StartAction)


function Tuyad:StopAction()
	local status = os.execute("/etc/init.d/tuyad stop")

	if status ~= true or status ~= 1 then
		self:add_error(100, "Failed to stop daemon", "tuyad")
		return self:ResponseOK({})
	end

	return self:ResponseOK({result = "Tuya daemon has been stopped successfully"})
end

-- POST /api/tuyad_f/actions/stop
local stop_action = Tuyad:action("stop", Tuyad.StopAction)

return Tuyad
