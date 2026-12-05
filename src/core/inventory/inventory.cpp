#include "core/inventory/inventory.hpp"

#include <limits>

namespace fantasy::core {

Quantity Inventory::quantity(ResourceId resource) const noexcept {
    const auto found = holdings_.find(resource);
    return found == holdings_.end() ? 0 : found->second;
}

InventoryResult Inventory::add(ResourceId resource, Quantity amount) {
    if (!resource.is_valid()) {
        return InventoryResult::invalid_resource;
    }
    const Quantity held = quantity(resource);
    if (amount > std::numeric_limits<Quantity>::max() - held) {
        return InventoryResult::overflow;
    }
    if (amount > 0) {
        holdings_[resource] = held + amount;
    }
    return InventoryResult::ok;
}

InventoryResult Inventory::remove(ResourceId resource, Quantity amount) {
    if (!resource.is_valid()) {
        return InventoryResult::invalid_resource;
    }
    const Quantity held = quantity(resource);
    if (amount > held) {
        return InventoryResult::shortfall;
    }
    if (amount == held) {
        holdings_.erase(resource);
    } else {
        holdings_[resource] = held - amount;
    }
    return InventoryResult::ok;
}

InventoryResult Inventory::transfer(Inventory& source, Inventory& destination,
                                    ResourceId resource, Quantity amount) {
    if (!resource.is_valid()) {
        return InventoryResult::invalid_resource;
    }
    const Quantity available = source.quantity(resource);
    if (amount > available) {
        return InventoryResult::shortfall;
    }
    if (&source == &destination) {
        return InventoryResult::ok;
    }
    if (amount > std::numeric_limits<Quantity>::max() - destination.quantity(resource)) {
        return InventoryResult::overflow;
    }
    // Both checks passed, so neither step below can fail.
    (void)source.remove(resource, amount);
    (void)destination.add(resource, amount);
    return InventoryResult::ok;
}

} // namespace fantasy::core
