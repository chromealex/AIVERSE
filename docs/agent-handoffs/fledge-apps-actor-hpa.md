# Route settings for shared actor maps

Implementation 3c93cee63f.

ActorRunner.h initializes both GameCore instances under the same environment.
The dedicated Fledge actor path used to reset the grid route threshold to
the default even if the CLI supplied an override. Pass the chosen value
to both instances. An arena without a grid has no threshold to set.

The new shared actor case passed in fixed and float, including a one-step
checkpoint verification with each forced setting. All six shared damage
cases also passed in both modes. Native actor replay checks remain pending.
