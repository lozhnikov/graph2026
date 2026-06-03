#ifndef METHODS_METHODS_HPP_
#define METHODS_METHODS_HPP_

#include <nlohmann/json.hpp>

namespace graph {

int DijkstraMethod(const nlohmann::json& input, nlohmann::json* output);

}

#endif
