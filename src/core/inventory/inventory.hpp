#pragma once

#include "core/simulation/stable_id.hpp"

#include <cstdint>
#include <map>

namespace fantasy::core {

// Non-negative integer quantity of a resource.
using Quantity = std::uint64_t;

// Outcome of a checked inventory operation. Anything other than `ok` leaves
// every inventory involved unchanged.
enum class InventoryResult {
    ok,
    invalid_resource, // the resource ID is the invalid sentinel
    shortfall,        // the source holds less than the requested quantity
    overflow,         // the result would exceed the maximum quantity
};

// Holds a non-negative quantity per resource. Quantities never overflow or go
// negative; operations report failure instead. Zero holdings are not stored.
// Iteration is by ascending ResourceId.
class Inventory {
public:
    [[nodiscard]] Quantity quantity(ResourceId resource) const noexcept;
    [[nodiscard]] bool empty() const noexcept { return holdings_.empty(); }
    [[nodiscard]] const std::map<ResourceId, Quantity>& holdings() const noexcept {
        return holdings_;
    }

    [[nodiscard]] InventoryResult add(ResourceId resource, Quantity amount);
    [[nodiscard]] InventoryResult remove(ResourceId resource, Quantity amount);

    // Moves `amount` from `source` to `destination`. Both limits are checked
    // before either inventory changes. Transferring within one inventory
    // succeeds when the amount is available and changes nothing.
    [[nodiscard]] static InventoryResult transfer(Inventory& source, Inventory& destination,
                                                  ResourceId resource, Quantity amount);

private:
    std::map<ResourceId, Quantity> holdings_;
};

} // namespace fantasy::core
