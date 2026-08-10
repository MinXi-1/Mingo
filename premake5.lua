workspace "Mingo"
	architecture "x64"

	configurations
	{
		"Debug",
		"Release",
		"Dist"
	}

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

IncludeDirs = {}
IncludeDirs["GLFW"] = "Mingo/vendor/GLFW/include"
IncludeDirs["spdlog"] = "Mingo/vendor/spdlog/include"
include "Mingo/vendor/GLFW"
project "Mingo"
	location "Mingo"
	kind "SharedLib"
	language "C++"
	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    pchheader "mgpch.h"
    pchsource "Mingo/src/mgpch.cpp"
	files
	{
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.cpp"
	}
	includedirs
	{
        "%{prj.name}/src",
        "%{IncludeDirs.spdlog}",
        "%{IncludeDirs.GLFW}"
	}
    links{
        "GLFW",
        "opengl32.lib"
    }
	filter "system:windows"
		cppdialect "C++20"
		staticruntime "On"
		systemversion "latest"

		defines
		{
			"MG_PLATFORM_WINDOWS",
			"MG_BUILD_DLL",
            "MG_ENABLE_ASSERTS"
		}

		postbuildcommands
		{
			("{COPY} %{cfg.buildtarget.relpath} ../bin/" .. outputdir .. "/Sandbox")
		}
	filter "configurations:Debug"
		defines "MINGO_DEBUG"
		symbols "On"

	filter "configurations:Release"
		defines "MINGO_RELEASE"
		optimize "On"

	filter "configurations:Dist"
		defines "MINGO_DIST"
		optimize "On"

project "Sandbox"
	location "Sandbox"
	kind "ConsoleApp"
		language "C++"
	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin-int/" .. outputdir .. "/%{prj.name}")
	files
	{
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.cpp"
	}
	includedirs
	{
		"Mingo/vendor/spdlog/include",
		"Mingo/src"
	}
	links
	{
		"Mingo"
	}

	filter "system:windows"
		cppdialect "C++20"
		staticruntime "On"
		systemversion "latest"

		defines
		{
			"MG_PLATFORM_WINDOWS",
            "MG_ENABLE_ASSERTS"
		}
	filter "configurations:Debug"
		defines "MINGO_DEBUG"
		symbols "On"

	filter "configurations:Release"
		defines "MINGO_RELEASE"
		optimize "On"

	filter "configurations:Dist"
		defines "MINGO_DIST"
		optimize "On"