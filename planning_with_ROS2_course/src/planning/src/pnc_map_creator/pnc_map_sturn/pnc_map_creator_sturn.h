#ifndef __PNC_MAP_STURN_H__
#define __PNC_MAP_STURN_H__

#include "pnc_map_creator_base.h"

namespace Planning
{
	class PNCMapCreatorSTurn : public PNCMapCreatorBase
	{
	public:
		PNCMapCreatorSTurn();
		PNCMap create_pnc_map() override;
	private:

		// Initializing map
		void init_pnc_map();

		// Draw a straight line along x-axis
		void draw_straight_x(const double & length, const double & plus_flag, const double & ratio=1.0); 

		// Draw an arc with anticlockwise as positive direction whereas clockwise as negative direction
		void draw_arc(const double & angle, const double & plus_flag, const double & ratio=1.0);
		
	};
} // namespace planning

#endif // __PNC_MAP_STURN_H__