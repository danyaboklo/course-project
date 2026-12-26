#pragma once
#include "Application.hpp"
#include <filesystem>

namespace geneapp
{
// Single-user HTTP transport. Listens exclusively on IPv4 loopback.
void Serve(Application& app, const std::filesystem::path& webRoot, unsigned short port);
}
