# -----------------------------------------------------------------------------

set(DREIZEHN_PB_SRC
    ${CMAKE_CURRENT_LIST_DIR}/PixelBuffer.cpp
    ${CMAKE_CURRENT_LIST_DIR}/PixelBufferFunctions.cpp
    ${CMAKE_CURRENT_LIST_DIR}/PixelBufferFunctions.h
    ${CMAKE_CURRENT_LIST_DIR}/PixelBuffer.h
)

# if (NOT DREIZEHN_SKIP_LIB)
#     add_library(DreiZehnPixelBuffer
#         ${DREIZEHN_PB_SRC}
#     )
#
#     target_include_directories(DreiZehnPixelBuffer PUBLIC
#         ${CMAKE_CURRENT_LIST_DIR}
#     )
# endif()
