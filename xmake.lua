target("invest-calc")
	set_kind("binary")
	set_languages("cxx23")
	set_rundir("$(projectdir)")

	-- common compiler flags
	add_cxflags("-Wpedantic", "-Wall", "-Wextra", "-Wno-deprecated", "-Wno-deprecated-declarations", "-march=native")
	add_ldflags("-march=native")

	if is_mode("debug") then
        add_defines("DEBUG")
		add_cxflags("-fno-omit-frame-pointer")
		add_ldflags("-fno-omit-frame-pointer")
    else is_mode("release")
        add_defines("RELEASE")
		add_cxflags("-flto")
		add_ldflags("-flto")
    end

	-- recursively search for .cpp files
	add_files("**.cpp|")

	add_includedirs("./")
target_end()