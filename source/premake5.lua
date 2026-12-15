gitVersioningCommand = "git describe --tags --dirty --always"
gitCurrentBranchCommand = "git symbolic-ref -q --short HEAD"

-- Quote the given string input as a C string
function cstrquote(value)
    if value == nil then
        return "\"\""
    end
    result = value:gsub("\\", "\\\\")
    result = result:gsub("\"", "\\\"")
    result = result:gsub("\n", "\\n")
    result = result:gsub("\t", "\\t")
    result = result:gsub("\r", "\\r")
    result = result:gsub("\a", "\\a")
    result = result:gsub("\b", "\\b")
    result = "\"" .. result .. "\""
    return result
end

dependencies = {
    basePath = "../deps"
}

function dependencies.load()
    dir = path.join(dependencies.basePath, "premake/*.lua")
    deps = os.matchfiles(dir)

    for i, dep in pairs(deps) do
        dep = dep:gsub(".lua", "")
        require(dep)
    end
end

function dependencies.imports()
    for i, proj in pairs(dependencies) do
        if type(i) == 'number' then
            proj.import()
        end
    end
end

function dependencies.projects()
    for i, proj in pairs(dependencies) do
        if type(i) == 'number' then
            proj.project()
        end
    end
end

newoption {
    trigger = "copy-to",
    description = "Optional, copy the EXE to a custom folder after build, define the path here if wanted.",
    value = "PATH"
}

newaction {
    trigger = "version",
    description = "Returns the version string for the current commit of the source code.",
    onWorkspace = function(wks)
        -- get current version via git
        local proc = assert(io.popen(gitVersioningCommand, "r"))
        local gitDescribeOutput = assert(proc:read('*a')):gsub("%s+", "")
        proc:close()
        local version = gitDescribeOutput

        proc = assert(io.popen(gitCurrentBranchCommand, "r"))
        local gitCurrentBranchOutput = assert(proc:read('*a')):gsub("%s+", "")
        local gitCurrentBranchSuccess = proc:close()
        if gitCurrentBranchSuccess then
            -- We got a branch name, check if it is a feature branch
            if gitCurrentBranchOutput ~= "develop" and gitCurrentBranchOutput ~= "master" then
                version = version .. "-" .. gitCurrentBranchOutput
            end
        end

        print(version)
        os.exit(0)
    end
}

newaction {
    trigger = "generate-buildinfo",
    description = "Sets up build information file.",
    onWorkspace = function(wks)
        -- get old version number from version.hpp if any
        local oldVersion = "(none)"
        local oldVersionHeader = io.open(wks.location .. "/src/version.hpp", "r")
        if oldVersionHeader ~= nil then
            local oldVersionHeaderContent = assert(oldVersionHeader:read('*l'))
            while oldVersionHeaderContent do
                m = string.match(oldVersionHeaderContent, "#define GIT_COMMIT (.+)%s*$")
                if m ~= nil then
                        oldVersion = m
                end

                oldVersionHeaderContent = oldVersionHeader:read('*l')
            end
        end
        
        -- get current version via git
        local proc = assert(io.popen(gitVersioningCommand, "r"))
        local gitDescribeOutput = assert(proc:read('*a')):gsub("%s+", "")
        proc:close()

        -- generate version.hpp with a revision number if not equal
        gitDescribeOutputQuoted = cstrquote(gitDescribeOutput)
        if oldVersion ~= gitDescribeOutputQuoted then
            -- get current git hash
            local proc = assert(io.popen("git rev-parse HEAD", "r"))
            local gitCommitHash = assert(proc:read('*a')):gsub("%s+", "")
            proc:close()

            -- get whether this is a clean revision (no uncommitted changes)
            proc = assert(io.popen("git status --porcelain", "r"))
            local revDirty = (assert(proc:read('*a')) ~= "")
            if revDirty then revDirty = 1 else revDirty = 0 end
            proc:close()

            -- get current branch name
            proc = assert(io.popen("git branch --show-current"))
            local branchName = proc:read('*l')

            -- branch for ci
            if branchName == nil or branchName == '' then
                proc = assert(io.popen("git show -s --pretty=%d HEAD"))
                local branchInfo = proc:read('*l')
                m = string.match(branchInfo, ".+,.+, ([^)]+)")
                if m ~= nil then
                    branchName = m
                end
            end

            if branchName == nil then
                branchName = "develop"
            end

            print("Detected branch: " .. branchName)

            -- get revision number via git
            local proc = assert(io.popen("git rev-list --count HEAD", "r"))
            local revNumber = assert(proc:read('*a')):gsub("%s+", "")

            print("Update " .. oldVersion .. " -> " .. gitDescribeOutputQuoted)

            -- write version header
            local versionHeader = assert(io.open(wks.location .. "/src/version.hpp", "w"))
            versionHeader:write("//\n")
            versionHeader:write("// Automatically generated by premake5, do not touch!\n")
            versionHeader:write("//\n")
            versionHeader:write("\n#pragma once\n\n")
            versionHeader:write("#define GIT_DIRTY " .. revDirty .. "\n")
            versionHeader:write("#define GIT_COMMIT " .. gitDescribeOutputQuoted .. "\n")
            versionHeader:write("#define GIT_BRANCH " .. cstrquote(branchName) .. "\n")
            versionHeader:write("#define GIT_REVISION " .. revNumber .. "\n")
            versionHeader:write("#define GIT_REVISION_STR \"r" .. revNumber .. "\"\n")

            local plutoRevision = 5354 -- last Guy build, anything after is possibly problematic for competitive games
            versionHeader:write("#define MIN_PLUTO_VER " .. plutoRevision .. "\n")

            versionHeader:close()
        end
    end
}

dependencies.load()

workspace "competitive-t5"
    startproject "plugin"
    location "./build"
    objdir "%{wks.location}/obj"
    targetdir "%{wks.location}/bin/%{cfg.platform}/%{cfg.buildcfg}"

    configurations { "Debug", "Staging", "Release" }
    language "C++"
    cppdialect "C++20"
    architecture "x86"
    systemversion "latest"
    
    symbols "On"
    staticruntime "Off"
    warnings "Extra"
    characterset "ASCII"

    filter "configurations:Release"
        optimize "Size"
        buildoptions { "/GL" }
        defines { "NDEBUG" }
        runtime "Release"
    filter {}

    filter "configurations:Staging"
        optimize "Size"
        buildoptions { "/GL" }
        defines { "NDEBUG", "STAGING_BUILD" }
        runtime "Release"
    filter {}

    filter "configurations:Debug"
        optimize "Debug"
        defines { "DEBUG", "_DEBUG", "STAGING_BUILD" }
    filter {}

project "plugin"
    kind "SharedLib"
    language "C++"
    targetname "ct5"

    filter "configurations:Release"
        linkoptions {
            "/LTCG",
            "/DYNAMICBASE:NO",
            "/BASE:0x7FF00000",
            "/FIXED",
            "/Brepro",
            "/INCREMENTAL:NO",
            "/PDBALTPATH:%_PDB%"
        }
    filter {}

    pchheader "std_include.hpp"
    pchsource "src/std_include.cpp"

    files { "./src/**.hpp", "./src/**.cpp" }
    includedirs { "./src", "%{prj.location}/src" }
    resincludedirs { "$(ProjectDir)src" }

    prebuildcommands { "pushd %{_MAIN_SCRIPT_DIR}", "premake5 generate-buildinfo", "popd" }

    postbuildcommands {
        'cmd /C move /Y "%{cfg.buildtarget.directory}/ct5.dll" "%LOCALAPPDATA%\\Plutonium-oldstable\\plugins"'
    }

    dependencies.imports()

group "Dependencies"
    dependencies.projects()