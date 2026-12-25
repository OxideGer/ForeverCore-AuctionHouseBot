# This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
#
# This file is free software; as a special exception the author gives
# unlimited permission to copy and/or distribute it, with or without
# modifications, as long as this notice is preserved.

# Undermine Exchange: tells the auctions of playerbots from those of real players for the core's auction house bot.
# Built by default, changes nothing until one of its settings is changed.

option(BUILD_AUCTION_HOUSE_BOT "Build the Undermine Exchange module (the auction house bot knows playerbots)" 1)
if(NOT BUILD_AUCTION_HOUSE_BOT)
  return()
endif()

add_library(auction-house-bot STATIC)
CollectAndAddSourceFiles(auction-house-bot ${CMAKE_CURRENT_SOURCE_DIR}
  EXCLUDE
    ${CMAKE_CURRENT_SOURCE_DIR}/conf
    ${CMAKE_CURRENT_SOURCE_DIR}/tests)
target_link_libraries(auction-house-bot
  PRIVATE
    trinity-core-interface
  PUBLIC
    game-interface)
# Which bot platform is built too. Generator expressions, so the order in which the modules are read does not matter.
target_compile_definitions(auction-house-bot PRIVATE
  $<$<TARGET_EXISTS:playerbot-v2>:AHBOT_WITH_PLAYERBOT_V2>
  $<$<TARGET_EXISTS:tortoisebots>:AHBOT_WITH_TORTOISEBOTS>)
set_target_properties(auction-house-bot PROPERTIES FOLDER "server")

trinity_add_module(auction-house-bot AddSC_auction_house_bot
  CONFIGS
    ${CMAKE_CURRENT_SOURCE_DIR}/conf/auction_house_bot.conf.dist)

# Unit tests of the rules: target auction-house-bot-tests
if(BUILD_TESTING)
  add_executable(auction-house-bot-tests tests/AuctionBotPlatform.cpp)
  target_include_directories(auction-house-bot-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/tests)
  target_link_libraries(auction-house-bot-tests PRIVATE trinity-core-interface game-interface Catch2::Catch2WithMain)
  set_target_properties(auction-house-bot-tests PROPERTIES FOLDER "tests")
endif()
