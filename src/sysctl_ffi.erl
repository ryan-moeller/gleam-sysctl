-module(sysctl_ffi).

-export([sysctl/1, sysctl/2,
	 sysctlbyname/1, sysctlbyname/2,
	 sysctlnametomib/1]).

-nifs([sysctl/1, sysctl/2,
       sysctlbyname/1, sysctlbyname/2,
       sysctlnametomib/1]).

-on_load(init/0).

init() ->
	erlang:load_nif("priv/sysctl_ffi", 0).

sysctl(_Mib) ->
	erlang:nif_error("NIF library not loaded").

sysctl(_Mib, _Value) ->
	erlang:nif_error("NIF library not loaded").

sysctlbyname(_Name) ->
	erlang:nif_error("NIF library not loaded").

sysctlbyname(_Name, _Value) ->
	erlang:nif_error("NIF library not loaded").

sysctlnametomib(_Name) ->
	erlang:nif_error("NIF library not loaded").
