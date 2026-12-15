add_library(GamePoliceAI STATIC PoliceAI.cxx PoliceDispatch.cxx)
target_compile_features(GamePoliceAI PUBLIC cxx_std_20)
target_include_directories(GamePoliceAI PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
