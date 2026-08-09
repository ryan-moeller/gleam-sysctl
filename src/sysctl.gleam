pub type Mib =
  List(Int)

pub type Error =
  Int

@external(erlang, "sysctl_ffi", "sysctl")
pub fn get(mib: Mib) -> Result(BitArray, Error)

@external(erlang, "sysctl_ffi", "sysctl")
pub fn set(mib: Mib, value: BitArray) -> Result(Nil, Error)

@external(erlang, "sysctl_ffi", "sysctlbyname")
pub fn getbyname(name: String) -> Result(BitArray, Error)

@external(erlang, "sysctl_ffi", "sysctlbyname")
pub fn setbyname(name: String) -> Result(Nil, Error)

@external(erlang, "sysctl_ffi", "sysctlnametomib")
pub fn nametomib(name: String) -> Result(Mib, Error)
