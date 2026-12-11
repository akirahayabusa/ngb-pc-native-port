#pragma once

struct BuildProfile;

// The CRI middleware's lock replaced by one with an owner, for the builds that have it (BuildProfile::cri_lock;
// kernel/cri_lock.cpp). false: its code is not where the profile says.
bool install_cri_lock(const BuildProfile &profile);
