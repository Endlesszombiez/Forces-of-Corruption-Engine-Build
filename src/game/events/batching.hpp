#pragma once
namespace events {
// Application owner serializes this call with scheduled execution, clearing
// and destruction. Transport callbacks may append outgoing events, but must
// not process/clear either queue or recursively invoke this batcher.
// Prepare complete batches before changing queue ownership. A preparation
// failure leaves all events outgoing (assigned frames may have changed). A publication failure can have sent to
// some peers: attempted batches stay scheduled; unattempted events return to
// outgoing in FIFO order and may be retried. No automatic network replay.
void Pack_Outgoing_Events(void* outgoing);
}
