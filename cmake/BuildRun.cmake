function(add_build_run_targets app_target asset_directory)
    if(NOT IS_DIRECTORY "${asset_directory}")
        message(FATAL_ERROR "Runtime asset directory not found: ${asset_directory}")
    endif()

    add_custom_target(copy_assets
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${asset_directory}"
            "$<TARGET_FILE_DIR:${app_target}>/assets"
        DEPENDS "${app_target}"
        COMMENT "Copying runtime assets beside ${app_target}"
        VERBATIM
    )

    add_custom_target(run
        COMMAND "$<TARGET_FILE:${app_target}>"
        DEPENDS copy_assets
        WORKING_DIRECTORY "$<TARGET_FILE_DIR:${app_target}>"
        USES_TERMINAL
        VERBATIM
    )
endfunction()
