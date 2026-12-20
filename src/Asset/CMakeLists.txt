set(STANDELONE_MODULES TRUE PARENT_SCOPE)

set(NYAANWORK_ASSET FALSE CACHE BOOL "Enable Asset module" FORCE)

set(NYAANWORK_ASSET_IMAGE FALSE CACHE BOOL "Enable Asset.Image submodule" FORCE)
set(NYAANWORK_ASSET_IMAGE_ITU_R CACHE INTERNAL "Default ITU recommendation" FORCE)
set(NYAANWORK_ASSET_IMAGE_TONEMAPPER CACHE INTERNAL "Default tonemapper" FORCE)
set(NYAANWORK_ASSET_IMAGE_TONEMAPPER_CONFIG CACHE INTERNAL "Default tonemapper config" FORCE)

set(NYAANWORK_ASSET_TILE FALSE CACHE BOOL "Enable Asset.Tile submodule" FORCE)

if (CONFIG_NYAANWORK_ASSET)
	set(NYAANWORK_ASSET TRUE CACHE BOOL "Enable Asset module" FORCE)

	if (CONFIG_NYAANWORK_ASSET_IMAGE)
		list_directory("${CMAKE_CURRENT_SOURCE_DIR}/Image" cpp MODULES_IMAGE)
		set(NYAANWORK_ASSET_IMAGE TRUE
			CACHE BOOL "Enable Asset.Image submodule" FORCE)

		set(ITU_Rs r2020 r709 r601 none)
		foreach(weights ${ITU_Rs})
			if (${CONFIG_NYAANWORK_ASSET_IMAGE_ITU_R_${weights}})
				set(NYAANWORK_ASSET_IMAGE_ITU_R "${weights}"
					CACHE INTERNAL "Default ITU recommendation" FORCE)
				break()
			endif()
		endforeach()

		set(TONEMAPPERs Hable None)
		set(TONEMAPPERs_CONFIGS_None none)
		set(TONEMAPPERs_CONFIGS_Hable Uncharted2_filmic)
		foreach(tonemapper ${TONEMAPPERs})
			foreach(config ${TONEMAPPERs_CONFIGS_${tonemapper}})
				if(${CONFIG_NYAANWORK_ASSET_IMAGE_TONEMAPPER_${tonemapper}_${config}})
					set(NYAANWORK_ASSET_IMAGE_TONEMAPPER "${tonemapper}"
						CACHE INTERNAL "Default tonemapper" FORCE)

					string(TOLOWER "${config}" config)
					set(NYAANWORK_ASSET_IMAGE_TONEMAPPER_CONFIG "${config}"
						CACHE INTERNAL "Default tonemapper config" FORCE)
					break()
				endif()
			endforeach()
		endforeach()
	endif()

	if (CONFIG_NYAANWORK_ASSET_TILE)
		list_directory("${CMAKE_CURRENT_SOURCE_DIR}/Tile" cpp MODULES_TILE)
		set(NYAANWORK_ASSET_TILE TRUE
			CACHE BOOL "Enable Asset.Tile submodule" FORCE)
	endif()
endif()

set(MODULES ${MODULES_IMAGE} ${MODULES_TILE}
	"${CMAKE_CURRENT_SOURCE_DIR}/Exception.cpp" PARENT_SCOPE)
