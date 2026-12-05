#include "core/inventory/inventory.hpp"

#include <catch2/catch_test_macros.hpp>

#include <limits>
#include <vector>

using namespace fantasy::core;

namespace {
const ResourceId grain = ResourceId::from_value(1);
const ResourceId wood = ResourceId::from_value(2);
constexpr Quantity max_quantity = std::numeric_limits<Quantity>::max();
} // namespace

TEST_CASE("inventory add and remove succeed within limits") {
    Inventory inventory;
    REQUIRE(inventory.quantity(grain) == 0);
    REQUIRE(inventory.add(grain, 5) == InventoryResult::ok);
    REQUIRE(inventory.add(grain, 3) == InventoryResult::ok);
    REQUIRE(inventory.quantity(grain) == 8);
    REQUIRE(inventory.remove(grain, 8) == InventoryResult::ok);
    REQUIRE(inventory.quantity(grain) == 0);
    REQUIRE(inventory.empty());
}

TEST_CASE("inventory rejects invalid resources") {
    Inventory inventory;
    REQUIRE(inventory.add(ResourceId{}, 1) == InventoryResult::invalid_resource);
    REQUIRE(inventory.remove(ResourceId{}, 1) == InventoryResult::invalid_resource);
    REQUIRE(inventory.empty());
}

TEST_CASE("inventory remove reports shortfall and changes nothing") {
    Inventory inventory;
    REQUIRE(inventory.add(grain, 4) == InventoryResult::ok);
    REQUIRE(inventory.remove(grain, 5) == InventoryResult::shortfall);
    REQUIRE(inventory.remove(wood, 1) == InventoryResult::shortfall);
    REQUIRE(inventory.quantity(grain) == 4);
}

TEST_CASE("inventory add detects overflow and changes nothing") {
    Inventory inventory;
    REQUIRE(inventory.add(grain, max_quantity) == InventoryResult::ok);
    REQUIRE(inventory.add(grain, 1) == InventoryResult::overflow);
    REQUIRE(inventory.quantity(grain) == max_quantity);
}

TEST_CASE("inventory transfer moves quantity between inventories") {
    Inventory source;
    Inventory destination;
    REQUIRE(source.add(grain, 10) == InventoryResult::ok);
    REQUIRE(Inventory::transfer(source, destination, grain, 4) == InventoryResult::ok);
    REQUIRE(source.quantity(grain) == 6);
    REQUIRE(destination.quantity(grain) == 4);
}

TEST_CASE("inventory transfer shortfall changes neither inventory") {
    Inventory source;
    Inventory destination;
    REQUIRE(source.add(grain, 3) == InventoryResult::ok);
    REQUIRE(Inventory::transfer(source, destination, grain, 4) == InventoryResult::shortfall);
    REQUIRE(source.quantity(grain) == 3);
    REQUIRE(destination.empty());
}

TEST_CASE("inventory transfer overflow changes neither inventory") {
    Inventory source;
    Inventory destination;
    REQUIRE(source.add(grain, 2) == InventoryResult::ok);
    REQUIRE(destination.add(grain, max_quantity - 1) == InventoryResult::ok);
    REQUIRE(Inventory::transfer(source, destination, grain, 2) == InventoryResult::overflow);
    REQUIRE(source.quantity(grain) == 2);
    REQUIRE(destination.quantity(grain) == max_quantity - 1);
}

TEST_CASE("inventory transfer within one inventory is checked and unchanged") {
    Inventory inventory;
    REQUIRE(inventory.add(grain, 5) == InventoryResult::ok);
    REQUIRE(Inventory::transfer(inventory, inventory, grain, 5) == InventoryResult::ok);
    REQUIRE(Inventory::transfer(inventory, inventory, grain, 6) == InventoryResult::shortfall);
    REQUIRE(inventory.quantity(grain) == 5);
}

TEST_CASE("inventory iterates by ascending resource ID") {
    Inventory inventory;
    REQUIRE(inventory.add(ResourceId::from_value(30), 1) == InventoryResult::ok);
    REQUIRE(inventory.add(ResourceId::from_value(4), 1) == InventoryResult::ok);
    REQUIRE(inventory.add(ResourceId::from_value(17), 1) == InventoryResult::ok);

    std::vector<ResourceId::value_type> order;
    for (const auto& [resource, quantity] : inventory.holdings()) {
        order.push_back(resource.value());
    }
    REQUIRE(order == std::vector<ResourceId::value_type>{4, 17, 30});
}
