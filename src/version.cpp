#include "uincampus/version.hpp"

namespace uincampus {

std::string version() {
    return std::to_string(VERSION_MAJEUR) + "." +
           std::to_string(VERSION_MINEUR) + "." +
           std::to_string(VERSION_PATCH);
}

}