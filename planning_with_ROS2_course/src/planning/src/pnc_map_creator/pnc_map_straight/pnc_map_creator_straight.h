#ifndef __PNC_MAP_STRAIGHT_H__
#define __PNC_MAP_STRAIGHT_H__

#include "pnc_map_creator_base.h"

namespace Planning
{
	class PNCMapCreatorStraight : public PNCMapCreatorBase
	{
	public:
		PNCMapCreatorStraight();
		PNCMap create_pnc_map() override;
	private:
		void init_pnc_map();     // initializing map
		void draw_straight_x(const double & length, const double & plus_flag, const double &ratio=1.0);  // Draw a straight line along the map
	};
} // namespace Planning

#endif // __PNC_MAP_STRAIGHT_H__