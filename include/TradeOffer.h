#ifndef TRADE_OFFER_H
#define TRADE_OFFER_H

#include <vector>

class TradeOffer {
private:
    int proposerIndex;
    int receiverIndex;
    std::vector<int> offeredPropertyPositions;
    std::vector<int> requestedPropertyPositions;
    int offeredCash;
    int requestedCash;

public:
    TradeOffer();
    TradeOffer(int proposer, int receiver,
               const std::vector<int>& offeredProps,
               const std::vector<int>& requestedProps,
               int offeredMoney, int requestedMoney);

    int getProposerIndex() const;
    int getReceiverIndex() const;
    const std::vector<int>& getOfferedPropertyPositions() const;
    const std::vector<int>& getRequestedPropertyPositions() const;
    int getOfferedCash() const;
    int getRequestedCash() const;
};

#endif // TRADE_OFFER_H
