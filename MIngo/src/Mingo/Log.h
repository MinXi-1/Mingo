#pragma once
#include "Core.h"
#include "spdlog\spdlog.h"
namespace Mingo {
	class MINGO_API Log{
	public:
		static void Init();
		inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() {
			return s_CoreLogger;
		}
		inline static std::shared_ptr<spdlog::logger>& GetClientLogger() {
			return s_ClientLogger;
		}
	private:
		static std::shared_ptr<spdlog::logger> s_CoreLogger;
		static std::shared_ptr<spdlog::logger> s_ClientLogger;
	};
}
// Core log macros
#define MG_CORE_ERROR(...) ::Mingo::Log::GetCoreLogger()->error(__VA_ARGS__)
#define MG_CORE_WARN(...)  ::Mingo::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define MG_CORE_INFO(...)  ::Mingo::Log::GetCoreLogger()->info(__VA_ARGS__)
#define MG_CORE_TRACE(...) ::Mingo::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define MG_CORE_FATAL(...) ::Mingo::Log::GetCoreLogger()->fatal(__VA_ARGS__)

// Client log macros
#define MG_ERROR(...)      ::Mingo::Log::GetClientLogger()->error(__VA_ARGS__)
#define MG_WARN(...)       ::Mingo::Log::GetClientLogger()->warn(__VA_ARGS__)
#define MG_INFO(...)       ::Mingo::Log::GetClientLogger()->info(__VA_ARGS__)
#define MG_TRACE(...)      ::Mingo::Log::GetClientLogger()->trace(__VA_ARGS__)