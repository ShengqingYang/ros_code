# Main Car Planning Loop

```mermaid
flowchart TD
    A[planning_process planning_callback] --> B[Reference line and obstacle projection]
    B --> C[DecisionCenter: path decision]
    C --> D[LocalPathPlanner create_local_path]
    D --> E[Project obstacles to local path]
    E --> F[DecisionCenter: speed decision]
    F --> G[LocalSpeedsPlanner cal_speed]
    G --> H[LocalTrajectoryCombiner combine_trajectory]
    H --> I[Publish planning/local_trajectory]
    I --> J[CarMoveCmd subscribes local_trajectory]
    J --> K[Find closest trajectory point to internal car_param]
    K --> L[Use path_point pose as current car TF pose]
    K --> M[Use speed_point.speed and path_point.theta to advance car_param]
    L --> N[Broadcast main car TF]
    M --> N
    N --> O[PlanningProcess get_location via TF lookup]
    O --> P[VehicleBase update_location loc_point_]
    P --> A

    Q[ObsMoveCmd internal obstacle kinematics] --> R[Broadcast obstacle TF]
    R --> O
```

## Notes

- Main car state is driven by the published local trajectory and then rebroadcast through TF.
- PlanningProcess does not read the trajectory directly for localization; it reads TF and writes into `loc_point_`.
- Obstacles are generated separately by `obs_move_cmd` and also enter planning through TF.
