include(CMakeFindDependencyMacro)
find_dependency(PluginRuntime 1.0.0 EXACT CONFIG COMPONENTS QtPluginSdk)
include("${CMAKE_CURRENT_LIST_DIR}/WorkbenchBaseline.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/LoomAiTargets.cmake")
