<div align="center">

# Undermine Exchange

**The Auction House Bot: always something to buy, always someone who buys.**

![Status](https://img.shields.io/badge/status-beta-E9B95C)
![For](https://img.shields.io/badge/for-ForeverCore-0078D6)
![License](https://img.shields.io/badge/license-GPL--2.0-8E6CC8)

</div>

Keeps the auction houses stocked and buys what players sell. It works with bots on the server or without them.

An optional module for [ForeverCore](https://github.com/Karrz1/ForeverCore), a server for WoW Forever.

## What it does

| | | |
|---|---|---|
| 📦 | **Seller** | Keeps the auction houses stocked |
| 💰 | **Buyer** | Buys what players put up for sale |
| 🤖 | **Knows the bots** | Finds PlayerbotV2 or TortoiseBots by itself and can treat bot auctions differently |
| 🏷️ | **Market prices** | Other modules can ask for the market price of an item |
| ♻️ | **Old settings work** | All setting names stay the same, also in `worldserver.conf` |

## Commands

| Command | Who | Effect |
|---|---|---|
| `.ahbot status` | game masters | shows stock and the bot platform |
| `.ahbot stats` | game masters | shows statistics |
| `.ahbot reload` | game masters | reads the settings again |

## What it needs

- Core changes from [pull request 673](https://github.com/Karrz1/ForeverCore/pull/673), which takes the bot out of the core. A ForeverCore that still has it built in cannot use this module
- The price tables of ForeverCore

## Install

The branch [dev-ForeverCore](https://github.com/OxideGer/ForeverCore/tree/dev-ForeverCore) already contains this module and everything it needs. With it, start at step 2.

1. Copy `src` and `tests` into your ForeverCore source folder
2. Configure with the module and build the worldserver:

   ```
   cmake -DBUILD_AUCTION_HOUSE_BOT=1 ...
   ```

3. In `worldserver.conf.d`, rename `auction_house_bot.conf.dist` to `auction_house_bot.conf` and set:

   ```ini
   AuctionHouseBot.Seller.Enabled = 1
   AuctionHouseBot.Buyer.Enabled = 1
   ```

Built by default. Seller and buyer can be used separately.

## State

Played on a beta server with PlayerbotV2 and the game client. Not tested: a live server with TortoiseBots.

- `.ahbot status` counts pieces, not auctions

## More details

- [AuctionHouseBot](src/modules/AuctionHouseBot/README.md)

The notes in the module folders come from the ForeverCore source. Where they differ about testing, this page is newer.

## Credits and license

Made by Tempritscher (OxideGer) with the help of Claude Code. Based on the Auction House Bot of TrinityCore and on Karrz's Classic pricing work for ForeverCore. New here: the move into a module, the bot platforms and the price hook.

Licensed under the [GNU General Public License, version 2](LICENSE), like TrinityCore and ForeverCore.

<sub>An unofficial fan project. Not affiliated with or endorsed by Blizzard Entertainment. World of Warcraft is a trademark of Blizzard Entertainment, Inc.</sub>
