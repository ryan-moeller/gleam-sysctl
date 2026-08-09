import gleam/bit_array
import gleam/io
import gleeunit
import sysctl
import sysctl/constants.{ctl_kern, kern_hostname}

pub fn main() -> Nil {
  gleeunit.main()
}

pub fn get_test() {
  let assert Ok(hostname) = sysctl.get([ctl_kern, kern_hostname])
  let assert Ok(hostname) = bit_array.to_string(hostname)
  io.println(hostname)
}

pub fn getbyname_test() {
  let assert Ok(hostname) = sysctl.getbyname("kern.hostname")
  let assert Ok(hostname) = bit_array.to_string(hostname)
  io.println(hostname)
}

pub fn nametomib_test() {
  let assert Ok(mib) = sysctl.nametomib("kern.hostname")
  assert mib == [ctl_kern, kern_hostname]
}
