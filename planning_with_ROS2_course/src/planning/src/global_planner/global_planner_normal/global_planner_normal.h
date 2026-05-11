#ifndef __GLOBAL_PLANNER_NORMAL_H__
#define __GLOBAL_PLANNER_NORMAL_H__

#include "global_planner_base.h"

namespace Planning
{
	class GlobalPlannerNormal : public GlobalPlannerBase
	{
	public:
		GlobalPlannerNormal();
		Path search_global_path(const PNCMap &pnc_map) override;
	};
} // namespace Planning

#endif // __GLOBAL_PLANNER_NORMAL_H__