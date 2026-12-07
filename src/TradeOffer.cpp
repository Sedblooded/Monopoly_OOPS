#include "TradeOffer.h"

TradeOffer::TradeOffer()
    : proposerIndex(-1), receiverIndex(-1), offeredCash(0), requestedCash(0) {}

TradeOffer::TradeOffer(int proposer, int receiver,
                       const std::vector<int>& offeredProps,
                       const std::vector<int>& requestedProps,
                       int offeredMoney, int requestedMoney)
    : proposerIndex(proposer), receiverIndex(receiver),
      offeredPropertyPositions(offeredProps),
      requestedPropertyPositions(requestedProps),
      offeredCash(offeredMoney), requestedCash(requestedMoney) {}

int TradeOffer::getProposerIndex() const {
    return proposerIndex;
}

int TradeOffer::getReceiverIndex() const {
    return receiverIndex;
}

const std::vector<int>& TradeOffer::getOfferedPropertyPositions() const {
    return offeredPropertyPositions;
}

const std::vector<int>& TradeOffer::getRequestedPropertyPositions() const {
    return requestedPropertyPositions;
}

int TradeOffer::getOfferedCash() const {
    return offeredCash;
}

int TradeOffer::getRequestedCash() const {
    return requestedCash;
}
