// This file is part of the Luau programming language and is licensed under MIT License; see LICENSE.txt for details
// This code is based on Lua 5.x implementation licensed under MIT License; see lua_LICENSE.txt for details
#pragma once

#include "lobject.h"

#define sizeCclosure(n) (offsetof(Closure, c.upvals) + sizeof(TValue) * (n))
#define sizeLclosure(n) (offsetof(Closure, l.uprefs) + sizeof(TValue) * (n))
#define getproto(cl) ((cl)->isC ? nullptr : (cl->l.p->optimized ? luaF_promoteproto(cl) : (cl)->l.p))

LUAI_FUNC Proto* luaF_newproto(lua_State* L);
LUAI_FUNC Proto* luaF_cloneproto(lua_State* L, Proto* source);
LUAI_FUNC Closure* luaF_newLclosure(lua_State* L, int nelems, LuaTable* e, Proto* p);
LUAI_FUNC Closure* luaF_newCclosure(lua_State* L, int nelems, LuaTable* e);
LUAI_FUNC UpVal* luaF_findupval(lua_State* L, StkId level);
LUAI_FUNC void luaF_close(lua_State* L, StkId level);
LUAI_FUNC void luaF_closeupval(lua_State* L, UpVal* uv, bool dead);
LUAI_FUNC void luaF_freeproto(lua_State* L, Proto* f, struct lua_Page* page);
LUAI_FUNC void luaF_freeclosure(lua_State* L, Closure* c, struct lua_Page* page);
LUAI_FUNC void luaF_freeupval(lua_State* L, UpVal* uv, struct lua_Page* page);
LUAI_FUNC const LocVar* luaF_getlocal(const Proto* func, int local_number, int pc);
LUAI_FUNC const LocVar* luaF_findlocal(const Proto* func, int local_reg, int pc);
// Appends a proto whose hotcount ran out to the hot queue without allocating; a full queue rearms the counter instead.
LUAI_FUNC void luaF_queuehot(lua_State* L, Proto* p);
// Resizes the hot queue; protos that no longer fit stop counting.
LUAI_FUNC void luaF_sethotqueuecapacity(lua_State* L, int capacity);
// Removes and returns up to max queued protos, oldest first; the removed protos stop counting.
LUAI_FUNC int luaF_takehot(lua_State* L, Proto** out, int max);
// Keeps a proto alive while code is generated for it away from the VM thread. Pins nest, and each needs an unpin.
// luaF_reservepins makes room for `count` more pins and can raise a memory error; luaF_pinhot then cannot fail.
LUAI_FUNC void luaF_reservepins(lua_State* L, int count);
LUAI_FUNC void luaF_pinhot(lua_State* L, Proto* p);
LUAI_FUNC void luaF_unpinhot(lua_State* L, Proto* p);
// A feedback slot is sealed when luaF_recordhit returns false.
LUAI_FUNC bool luaF_recordhit(lua_State* L, Closure* func, Closure* target, uint32_t slotid);
// Define it in header to force inlining
LUAI_FUNC inline Proto* luaF_promoteproto(Closure* cl)
{
    LUAU_ASSERT(!cl->isC);
    while (cl->l.p->optimized != nullptr)
    {
        cl->l.p = cl->l.p->optimized;
        cl->stacksize = cl->l.p->maxstacksize;
    }
    return cl->l.p;
}
