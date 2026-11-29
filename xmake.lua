add_rules("mode.debug", "mode.release")

target("base128")
    set_kind("static")
    add_files("src/base128.c")
    add_includedirs("include", {public = true})
    set_languages("c11")

target("base128_cli")
    set_kind("binary")
    add_deps("base128")
    add_files("src/main.c")
    set_languages("c11")
