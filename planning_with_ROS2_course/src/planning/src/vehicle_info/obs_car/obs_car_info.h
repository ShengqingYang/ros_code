#ifndef __OBS_CAR_INFO_H__
#define __OBS_CAR_INFO_H__

#include "vehicle_info_base.h"

namespace Planning
{
	class ObsCar : public VehicleBase
	{
	public:
		ObsCar(const int & id);

		// Conversion of location point to frenet coordinate
		void vehicle_cartesian_to_frenet(const Referline & refer_line) override; // Projection point parameter of location point on the reference line
		void vehicle_cartesian_to_frenet_2path(
			const LocalPath & local_path,
			const Referline & refer_line,
			const std::shared_ptr<VehicleBase> & car
		) override;
	};
}


#endif // __OBS_CAR_INFO_H__