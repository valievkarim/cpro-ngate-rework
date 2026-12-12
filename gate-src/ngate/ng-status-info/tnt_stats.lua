res = {}
res["runtime info"] = box.runtime.info()
res["slab info"] = box.slab.info()
res["memory"] = box.info.memory()
res["info"] = box.info
res["session count"] = box.space.ng_session:count()
res["session consistency"] = check_sessions_consistency(nil)
return res

