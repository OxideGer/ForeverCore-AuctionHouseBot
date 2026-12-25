# Undermine Exchange, details

The seller and the buyer are ForeverCore's own Auction House Bot. This module answers two questions for it.

| Setting | PlayerbotV2 | TortoiseBots | no bots |
|---|---|---|---|
| found by `AuctionHouseBot.Platform = "auto"` | yes | yes | yes |
| `AuctionHouseBot.Seller.CountBotListings = 1` (the auctions of bots count as stock) | yes | yes | no effect |
| `AuctionHouseBot.Buyer.BotListings = 0` (buy from real players only) | yes | yes | no effect |

A bot is known by its session, not by account names, so renamed bot accounts change nothing. Bots with auctions are remembered in the
characters table `auctionhousebot_bot_seller`, which the module makes itself.

Core hooks: `AuctionHouseScript::CanAuctionBotBuy` and `AuctionHouseScript::IsAuctionBotStock`.
