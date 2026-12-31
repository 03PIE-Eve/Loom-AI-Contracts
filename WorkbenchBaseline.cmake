include("${PluginRuntime_DIR}/WorkbenchHostReleaseContract.cmake")
if(NOT WorkbenchHost_VERSION STREQUAL "2.2.12" OR NOT WorkbenchHost_BUNDLE_CONTRACT STREQUAL "9")
    message(FATAL_ERROR "Loom AI requires Workbench SDK 2.2.12 (contract 9)")
endif()
