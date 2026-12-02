local FunctionService = require("api/FunctionService")

local Tuyad = FunctionService:new()

-- Wrong output for status
-- GET /api/tuyad_f/status
function Tuyad:GET_TYPE_status()
	local status = io.popen("ubus call service list '{\"name\":\"tuyad\",\"verbose\":true}'")
	if not status then
		self:add_critical_error(100, "Unable to get program status")
	end

	return self:ResponseOK({
		result = "Tuya is running"
	})
end

function Tuyad:StartAction()
	local status = os.execute("/etc/init.d/tuyad start")

	if status ~= true or status ~= 0 then
		self:add_error(100, "Failed to start daemon", "tuyad")
		return self:ResponseOK({})
	end

	return self:ResponseOK({result = "Tuya daemon has started successfully"})
end

-- POST /api/tuyad_f/actions/start
local start_action = Tuyad:action("start", Tuyad.StartAction)


function Tuyad:StopAction()
	local status = os.execute("/etc/init.d/tuyad stop")

	if status ~= true or status ~= 1 then
		self:add_error(100, "Failed to stop daemon", "tuyad")
		return self:ResponseOK({})
	end

	return self:ResponseOK({result = "Tuya daemon has stopped successfully"})
end

-- POST /api/tuyad_f/actions/stop
local stop_action = Tuyad:action("stop", Tuyad.StopAction)

return Tuyad
