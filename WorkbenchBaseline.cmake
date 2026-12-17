include("${PluginRuntime_DIR}/WorkbenchHostReleaseContract.cmake")
if(NOT WorkbenchHost_VERSION STREQUAL "2.1.0" OR NOT WorkbenchHost_BUNDLE_CONTRACT STREQUAL "8")
    message(FATAL_ERROR "Loom AI requires Workbench SDK 2.1.0 (contract 8)")
endif()
