/*
 * Copyright (c) 2026 Ryan Moeller
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <sys/param.h>
#include <sys/sysctl.h>
#include <assert.h>
#include <errno.h>
#include <stdio.h>

#include <erl_nif.h>

/* TODO: Result(BitArray?, Error) return encoding */
static ERL_NIF_TERM
sysctl_nif(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
	assert(argc == 1 || argc == 2);

	ERL_NIF_TERM mib = argv[0];
	unsigned namelen;
	if (!enif_get_list_length(env, mib, &namelen))
		return (enif_make_badarg(env));
	if (namelen < 2 || namelen > CTL_MAXNAME)
		return (enif_make_badarg(env));
	int name[namelen];
	for (unsigned i = 0; i < namelen; i++) {
		ERL_NIF_TERM head;
		if (!enif_get_list_cell(env, mib, &head, &mib) ||
		    !enif_get_int(env, head, &name[i]))
			return (enif_make_badarg(env));
	}

	ErlNifBinary value;
	if (argc == 1) {
		value.data = NULL;
		value.size = 0;
	} else {
		ERL_NIF_TERM new = argv[1];
		if (!enif_inspect_binary(env, new, &value))
			return (enif_make_badarg(env));
	}

	/* TODO: control whether to get the old value or just set */
	size_t oldlen;
	if (sysctl(name, namelen, NULL, &oldlen, NULL, 0) != 0) {
		int error = errno;
		if (error != ENOMEM)
			return (enif_make_tuple2(env,
			    enif_make_atom(env, "error"),
			    enif_make_int(env, error)));
	}

	/* TODO: oversize/resize to handle values that change size */
	ERL_NIF_TERM old;
	unsigned char *oldp = enif_make_new_binary(env, oldlen, &old);
	if (sysctl(name, namelen, oldp, &oldlen, value.data, value.size) != 0) {
		int error = errno;
		return (enif_make_tuple2(env,
		    enif_make_atom(env, "error"),
		    enif_make_int(env, error)));
	}

	return (enif_make_tuple2(env, enif_make_atom(env, "ok"), old));
}

static ERL_NIF_TERM
sysctlbyname_nif(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
	assert(argc == 1 || argc == 2);

	ERL_NIF_TERM mib = argv[0];
	ErlNifBinary nam;
	if (!enif_inspect_binary(env, mib, &nam))
		return (enif_make_badarg(env));
	char name[BUFSIZ]; /* XXX: There is no size limit in the kernel. */
	if (nam.size >= sizeof(name))
		return (enif_make_badarg(env));
	memcpy(name, nam.data, nam.size);
	name[nam.size] = '\0';

	ErlNifBinary value;
	if (argc == 1) {
		value.data = NULL;
		value.size = 0;
	} else {
		ERL_NIF_TERM new = argv[1];
		if (!enif_inspect_binary(env, new, &value))
			return (enif_make_badarg(env));
	}

	/* TODO: control whether to get the old value or just set */
	size_t oldlen;
	if (sysctlbyname(name, NULL, &oldlen, NULL, 0) != 0) {
		int error = errno;
		if (error != ENOMEM)
			return (enif_make_tuple2(env,
			    enif_make_atom(env, "error"),
			    enif_make_int(env, error)));
	}

	/* TODO: oversize/resize to handle values that change size */
	ERL_NIF_TERM old;
	unsigned char *oldp = enif_make_new_binary(env, oldlen, &old);
	if (sysctlbyname(name, oldp, &oldlen, value.data, value.size) != 0) {
		int error = errno;
		return (enif_make_tuple2(env,
		    enif_make_atom(env, "error"),
		    enif_make_int(env, error)));
	}

	return (enif_make_tuple2(env, enif_make_atom(env, "ok"), old));
}

static ERL_NIF_TERM
sysctlnametomib_nif(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
	assert(argc == 1);
	ErlNifBinary nam;
	if (!enif_inspect_binary(env, argv[0], &nam))
		return (enif_make_badarg(env));
	char name[BUFSIZ]; /* XXX: There is no size limit in the kernel. */
	if (nam.size >= sizeof(name))
		return (enif_make_badarg(env));
	memcpy(name, nam.data, nam.size);
	name[nam.size] = '\0';

	int mib[CTL_MAXNAME];
	size_t size = nitems(mib);
	if (sysctlnametomib(name, mib, &size) != 0) {
		int error = errno;
		return (enif_make_tuple2(env,
		    enif_make_atom(env, "error"),
		    enif_make_int(env, error)));
	}

	assert(size <= CTL_MAXNAME);
	ERL_NIF_TERM a[size];
	for (size_t i = 0; i < size; i++)
		a[i] = enif_make_int(env, mib[i]);
	return (enif_make_tuple2(env,
	    enif_make_atom(env, "ok"),
	    enif_make_list_from_array(env, a, size)));
}

static ErlNifFunc nif_funcs[] = {
	{"sysctl", 1, sysctl_nif, ERL_NIF_DIRTY_JOB_CPU_BOUND},
	{"sysctl", 2, sysctl_nif, ERL_NIF_DIRTY_JOB_CPU_BOUND},
	{"sysctlbyname", 1, sysctlbyname_nif, ERL_NIF_DIRTY_JOB_CPU_BOUND},
	{"sysctlbyname", 2, sysctlbyname_nif, ERL_NIF_DIRTY_JOB_CPU_BOUND},
	{"sysctlnametomib", 1, sysctlnametomib_nif},
};

ERL_NIF_INIT(sysctl_ffi, nif_funcs, NULL, NULL, NULL, NULL)
