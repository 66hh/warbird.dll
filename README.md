# warbird

msvc内部warbird混淆插件的简单demo

使用方法:

cl.exe test.cpp /GL /link /LTCG /wbrddll:"warbird.dll" /wbrdlog:"test.log" /wbrdcfg:"wbrd.cfg"
