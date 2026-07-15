#include "Product.h"

using json::JsonObject;
using json::JsonValue;

JsonValue Product::ToJson() const {
    JsonObject object;
    object["id"] = JsonValue(static_cast<double>(id));
    object["name"] = JsonValue(name);
    object["quantity"] = JsonValue(static_cast<double>(quantity));
    object["price"] = JsonValue(price);
    return JsonValue(object);
}

Product Product::FromJson(const JsonValue& value) {
    const JsonObject& object = value.AsObject();

    Product product;
    product.id = static_cast<int>(object.at("id").AsNumber());
    product.name = object.at("name").AsString();
    product.quantity = static_cast<int>(object.at("quantity").AsNumber());
    product.price = object.at("price").AsNumber();
    return product;
}
