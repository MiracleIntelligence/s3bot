#pragma once

namespace services {

bool init_lora();
bool is_lora_available();
bool fetch_distance(float &meters);

} // namespace services
