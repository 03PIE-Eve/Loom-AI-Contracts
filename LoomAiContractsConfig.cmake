include(CMakeFindDependencyMacro)
find_dependency(PluginRuntime 0.5.0 EXACT CONFIG COMPONENTS QtPluginSdk)
include("${CMAKE_CURRENT_LIST_DIR}/WorkbenchBaseline.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/LoomAiTargets.cmake")
