Dictionary
==========

This section of the documentation details the built-in constants, as well as the behavior of each built-in function and
its inputs.

#########
Constants
#########

Constants are special variables built into the language. You can use them at any time, but you cannot change their
values or create a new variable with the same name as a constant.

-----------------
General Constants
-----------------

:organic:code:`pi`
   A numeric constant, equal to the standard mathematical constant `pi <https://en.wikipedia.org/wiki/Pi>`__, or
   approximately :organic:mono:`3.141592`.

:organic:code:`tau`
   A numeric constant, equal to twice the value of :organic:code:`pi`, or approximately :organic:mono:`6.283184`.

:organic:code:`e`
   A numeric constant, equal to the standard mathematical constant `e
   <https://en.wikipedia.org/wiki/E_(mathematical_constant)>`__, or approximately :organic:mono:`2.71828`.

:organic:code:`true`, :organic:code:`false`
   These are boolean constants. They can be used in place of conditional statements, such as
   :organic:code:`frequency < 440`, to represent a conditional that does not change.

.. _sequence-order:

------------------------
Sequence Order Constants
------------------------

These constants are used in the :organic:code:`order` input of the :organic:code:function:`sequence` function, to
control the order in which the values in the sequence are traversed.

:organic:code:`forward`
   Traverse the values in the order they are specified.

:organic:code:`backward`
   Traverse the values in the opposite order from which they are specified.

:organic:code:`shuffle`
   Traverse the values in random order, with no repeated values.

.. _random-type:

---------------------
Random Type Constants
---------------------

These constants are used in the :organic:code:`type` input of the :organic:code:function:`random` function, to control
how the returned value changes in between random number selections.

:organic:code:`stay`
   Keep the returned value constant until the next selection.

:organic:code:`linear`
   Linearly interpolate the returned value between the current selection and the next selection.

.. _round-direction:

-------------------------
Round Direction Constants
-------------------------

These constants are used in the :organic:code:`direction` input of the :organic:code:function:`round` function, to
control the direction in which the :organic:code:`value` input is rounded.

:organic:code:`nearest`
   Round the value to the nearest whole number. With this option, values ending in :organic:mono:`.5` will be rounded
   away from :organic:mono:`0`. For example, :organic:mono:`1.5` would be rounded to :organic:mono:`2`, and
   :organic:mono:`-1.5` would be rounded to :organic:mono:`-2`.

:organic:code:`up`
   Round the value up to the next whole number. This option always rounds in the positive direction, regardless of sign.

:organic:code:`down`
   Round the value down to the previous whole number. This option always rounds in the negative direction, regardless of
   sign.

.. _distort-type:

----------------------
Distort Type Constants
----------------------

These constants are used in the :organic:code:`type` input of the :organic:code:function:`distort` function, to control
the method of distortion.

:organic:code:`hard-clip`
   Increase the volume of the target audio source, clipping the result so that samples do not exceed :organic:mono:`1`
   or :organic:mono:`-1`.

:organic:code:`soft-clip`
   Similar to :organic:code:`hard-clip`, but with smoothing applied near :organic:mono:`1` and :organic:mono:`-1` to
   ensure that samples do not exceed these values, instead of clipping. This results in distortion that is smoother,
   with fewer high harmonics.

:organic:code:`hard-fold`
   Increase the volume of the target audio source, mirroring any samples that exceed :organic:mono:`1` back towards
   :organic:mono:`-1`, and vice versa. This mirroring can happen any number of times, so increasing the amount of
   distortion can cause a sample to be mirrored back and forth more than once.

:organic:code:`soft-fold`
   Similar to :organic:code:`hard-fold`, but with smoothing applied near :organic:mono:`1` and :organic:mono:`-1`. This
   results in distortion that is smoother, with fewer high harmonics.

-------------------
Note Name Constants
-------------------

These numeric constants can be used to specify frequencies that correspond to the notes in the Western chromatic scale.
The format is the note name, followed by an optional :code:`s` or :code:`f` to indicate a sharp or flat note,
respectively, followed by the octave number from :organic:mono:`0-9`. For example, :organic:code:`a4` refers to A in the
4th octave, or :organic:mono:`440` :term:`Hz <hertz>`, and :organic:code:`fs6` refers to F sharp in the 6th octave, or
:organic:mono:`1479.98` Hz.

#########
Functions
#########

The following sections detail the behavior and inputs for every built-in function in Organic. Each entry begins with the
function's name, followed by the type of value it returns. The lines below the function name list any required inputs
and their types. Next, the function's standard behavior is described. Finally, any optional inputs are listed, along
with their types and a description of how their use affects the behavior of the function. For both required and optional
inputs, if the input provides any fillable values, their names and types will be listed in parentheses after the primary
input's information.

-----------
Controllers
-----------

These functions are used to automate the values of other parameters, and can typically be nested to an arbitrary depth.

.. organic:function:: time
   :return: number

   Returns the time in milliseconds since the start of the program.

.. organic:function:: hold
   :return: :organic:match:`value`

   .. organic:input:: value
      :type: anything

   .. organic:input:: length
      :type: number

   Returns :organic:code:`value` for :organic:code:`length` milliseconds, then stops.

.. organic:function:: lfo
   :return: number

   .. organic:input:: from
      :type: number

   .. organic:input:: to
      :type: number

   .. organic:input:: length
      :type: number

   Generates a sinusoidal interpolation between :organic:code:`from` and :organic:code:`to`, with a period equal to
   :organic:code:`length` milliseconds. Stops after one period is completed.

.. organic:function:: sweep
   :return: number

   .. organic:input:: from
      :type: number

   .. organic:input:: to
      :type: number

   .. organic:input:: length
      :type: number

   Generates a linear interpolation between :organic:code:`from` and :organic:code:`to`, lasting for
   :organic:code:`length` milliseconds. Stops after reaching :organic:code:`to`.

.. organic:function:: sequence
   :return: :organic:match:item:`values`

   .. organic:input:: values
      :type: list of anything

   Steps through :organic:code:`values` one value at a time, waiting until each value stops before moving on to the
   next. Stops after each value has been completed once.

   **Optional Inputs**

   .. organic:input:: order
      :type: :organic:code:`forward` | :organic:code:`backward` | :organic:code:`shuffle`
      :default: :organic:code:`forward`

      Use this input to control the order in which the specified values are traversed. Note that the function will stop
      if the value specified for this input stops. See :ref:`sequence-order` for details on the constants used in this
      input.

.. organic:function:: envelope
   :return: number

   .. organic:input:: attack
      :type: number

   .. organic:input:: release
      :type: number

   Generates a linear interpolation between :organic:mono:`0` and :organic:mono:`1` with a length of
   :organic:code:`attack` milliseconds, followed by a linear interpolation between :organic:mono:`1` and
   :organic:mono:`0` with a length of :organic:code:`release` milliseconds. Stops after :organic:code:`attack` and
   :organic:code:`release` have both completed.

   **Optional Inputs**

   .. organic:input:: from
      :type: number
      :default: :organic:code:`0`

      Use this input to specify a different minimum value. This applies to both the beginning of :organic:code:`attack`
      and the end of :organic:code:`release`.

   .. organic:input:: to
      :type: number
      :default: :organic:code:`1`

      Use this input to specify a different maximum value.

   .. organic:input:: sustain
      :type: number
      :default: :organic:code:`0`

      Use this input to specify the length of time to hold :organic:code:`to` in between :organic:code:`attack` and
      :organic:code:`release`.

.. organic:function:: repeat
   :return: :organic:match:`value`

   .. organic:input:: value
      :type: anything

   Restarts :organic:code:`value` when it stops. By default, this causes :organic:code:`value` to repeat infinitely.

   **Optional Inputs**

   .. organic:input:: repeats
      :type: number
      :default: :organic:code:`0`

      Use this input to specify a finite number of repeats. If a number other than :organic:mono:`0` is specified, the
      function will stop after the final repeat.

.. organic:function:: random
   :return: number

   .. organic:input:: from
      :type: number

   .. organic:input:: to
      :type: number

   .. organic:input:: length
      :type: number

   Generates a random number between :organic:code:`from` and :organic:code:`to`, holding it for :organic:code:`length`
   milliseconds. Stops after :organic:code:`length` milliseconds have elapsed.

   **Optional Inputs**

   .. organic:input:: type
      :type: :organic:code:`stay` | :organic:code:`linear`
      :default: :organic:code:`stay`

      Use this input to control the behavior of the returned value during the length of the function. See
      :ref:`random-type` for details on the constants used in this input.

.. organic:function:: limit
   :return: number

   .. organic:input:: value
      :type: number

   .. organic:input:: min
      :type: number

   .. organic:input:: max
      :type: number

   Restricts :organic:code:`value` to the inclusive range between :organic:code:`min` and :organic:code:`max`. A number
   is always returned, but if :organic:code:`value` goes below :organic:code:`min` or above :organic:code:`max`, the
   corresponding bound is returned instead of the original :organic:code:`value`. Stops when :organic:code:`value`
   stops.

.. organic:function:: trigger
   :return: :organic:match:`value`

   .. organic:input:: value
      :type: anything

   .. organic:input:: condition
      :type: boolean

   Waits until :organic:code:`condition` evaluates to :organic:code:`true`, then starts and returns
   :organic:code:`value` until it stops. Stops when :organic:code:`value` stops.

.. organic:function:: if
   :return: :organic:match:`if-true`

   .. organic:input:: condition
      :type: boolean

   .. organic:input:: if-true
      :type: anything

   .. organic:input:: if-false
      :type: :organic:match:`if-true`

   Returns :organic:code:`if-true` if :organic:code:`condition` evaluates to :organic:code:`true`, otherwise returns
   :organic:code:`if-false`. :organic:code:`if-true` and :organic:code:`if-false` can be of any type, as long as they
   are both of the same type. Stops when :organic:code:`condition` stops.

.. organic:function:: not
   :return: boolean

   .. organic:input:: value
      :type: boolean

   Returns :organic:code:`true` if :organic:code:`value` evaluates to :organic:code:`false`, otherwise returns
   :organic:code:`false`. Stops when :organic:code:`value` stops.

.. organic:function:: all
   :return: boolean

   .. organic:input:: values
      :type: list of boolean

   Returns :organic:code:`true` if all items in :organic:code:`values` evaluate to :organic:code:`true`, otherwise
   returns :organic:code:`false`. Stops when any item in :organic:code:`values` stops.

.. organic:function:: any
   :return: boolean

   .. organic:input:: values
      :type: list of boolean

   Returns :organic:code:`true` if any item in :organic:code:`values` evaluates to :organic:code:`true`, otherwise
   returns :organic:code:`false`. Stops when any item in :organic:code:`values` stops.

.. organic:function:: none
   :return: boolean

   .. organic:input:: values
      :type: list of boolean

   Returns :organic:code:`true` if all items in :organic:code:`values` evaluate to :organic:code:`false`, otherwise
   returns :organic:code:`false`. Stops when any item in :organic:code:`values` stops.

.. organic:function:: min
   :return: number

   .. organic:input:: values
      :type: list of number

   Returns the minimum value in :organic:code:`values`. Stops when any item in :organic:code:`values` stops.

.. organic:function:: min
   :return: number

   .. organic:input:: values
      :type: list of number

   Returns the maximum value in :organic:code:`values`. Stops when any item in :organic:code:`values` stops.

.. organic:function:: round
   :return: number

   .. organic:input:: value
      :type: number

   Rounds :organic:code:`value` to the nearest whole number. Stops when :organic:code:`value` stops.

   **Optional Inputs**

   .. organic:input:: step
      :type: number
      :default: :organic:code:`1`

      Use this input to round to increments other than whole numbers. For example, if :organic:code:`step` is
      :organic:mono:`2`, :organic:code:`value` will be rounded to the nearest multiple of :organic:mono:`2`. Values less
      than :organic:mono:`1` are also valid, such as :organic:mono:`0.5` or :organic:mono:`0.33`.

   .. organic:input:: direction
      :type: :organic:code:`nearest` | :organic:code:`up` | :organic:code:`down`
      :default: :organic:code:`nearest`

      Use this input to control the direction in which :organic:code:`value` is rounded. See :ref:`round-direction` for
      details on the constants used in this input.

.. organic:function:: absolute
   :return: number

   .. organic:input:: value
      :type: number

   Returns the positive version of :organic:code:`value`, regardless of its original sign. Stops when
   :organic:code:`value` stops.

.. organic:function:: modulo
   :return: number

   .. organic:input:: value
      :type: number

   .. organic:input:: divisor
      :type: number

   Returns the remainder after attempting to divide :organic:code:`value` evenly by :organic:code:`divisor`. If
   :organic:code:`value` is negative, the result will be negative, but the sign of :organic:code:`divisor` does not
   affect the result. If :organic:code:`divisor` is equal to :organic:mono:`0`, returns :organic:mono:`0`. Stops when
   :organic:code:`value` or :organic:code:`divisor` stops.

.. organic:function:: logarithm
   :return: number

   .. organic:input:: value
      :type: number

   Returns the logarithm of :organic:code:`value` in base :organic:mono:`10`, or in other words, the exponent to which
   :organic:mono:`10` must be raised in order to get :organic:code:`value`. If :organic:code:`value` is less than or
   equal to :organic:mono:`0`, returns :organic:mono:`0`. Stops when :organic:code:`value` stops.

   **Optional Inputs**

   .. organic:input:: base
      :type: number
      :default: :organic:code:`10`

      Use this input to specify a different base for the logarithm. If :organic:code:`base` is equal to
      :organic:mono:`1` or less than or equal to :organic:mono:`0`, the function will return :organic:mono:`0`. If
      :organic:code:`base` is specified, the function will also stop when :organic:code:`base` stops.

.. organic:function:: amplitude
   :return: number

   .. organic:input:: source
      :type: audio source

   Returns the amplitude of :organic:code:`source`, or in other words, the shape of its waveform over time. If the
   program output is in stereo, returns the average amplitude across all channels. Stops when :organic:code:`source`
   stops. This function does not produce any audio on its own, but it does not prevent :organic:code:`source` from
   producing audio if it is used elsewhere as a normal audio source.

.. organic:function:: map
   :return: :organic:match:`template`

   .. organic:input:: values
      :type: list of anything

   .. organic:input:: template
      :type: anything
      :fillable: value ~ :organic:match:item:`values`

   Returns a list that contains a copy of :organic:code:`template` for each value in :organic:code:`values`. The
   fillable value :organic:code:`value` can be used in :organic:code:`template` to access the value from
   :organic:code:`values` that corresponds to that copy. Stops when :organic:code:`values` stops.

-------------
Audio Sources
-------------

These functions are used to create various sources of audio, such as oscillating waveforms or pre-recorded sounds.

.. organic:function:: sine
   :return: audio source

   .. organic:input:: frequency
      :type: number

   Generates a `sine wave <https://en.wikipedia.org/wiki/Sine_wave>`__ with the specified frequency.

   **Optional Inputs**

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the generated sine wave. Any number greater than or equal to
      :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the generated sine wave. Valid values are in the range from
      :organic:mono:`-1` to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and
      :organic:mono:`1` sends all output to the right speaker. If :option:`--mono` is specified, this input has no
      effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the generated sine wave. Effects will be applied in the order they are
      specified in this input.

.. organic:function:: square
   :return: audio source

   .. organic:input:: frequency
      :type: number

   Generates a `square wave <https://en.wikipedia.org/wiki/Square_wave_(waveform)>`__ with the specified frequency.

   **Optional Inputs**

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the generated square wave. Any number greater than or equal
      to :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the generated square wave. Valid values are in the range from
      :organic:mono:`-1` to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and
      :organic:mono:`1` sends all output to the right speaker. If :option:`--mono` is specified, this input has no
      effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the generated square wave. Effects will be applied in the order they are
      specified in this input.

.. organic:function:: triangle
   :return: audio source

   .. organic:input:: frequency
      :type: number

   Generates a `triangle wave <https://en.wikipedia.org/wiki/Triangle_wave>`__ with the specified frequency.

   **Optional Inputs**

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the generated triangle wave. Any number greater than or equal
      to :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the generated triangle wave. Valid values are in the range from
      :organic:mono:`-1` to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and
      :organic:mono:`1` sends all output to the right speaker. If :option:`--mono` is specified, this input has no
      effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the generated triangle wave. Effects will be applied in the order they
      are specified in this input.

.. organic:function:: saw
   :return: audio source

   .. organic:input:: frequency
      :type: number

   Generates a `saw wave <https://en.wikipedia.org/wiki/Sawtooth_wave>`__ with the specified frequency.

   **Optional Inputs**

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the generated saw wave. Any number greater than or equal to
      :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the generated saw wave. Valid values are in the range from
      :organic:mono:`-1` to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and
      :organic:mono:`1` sends all output to the right speaker. If :option:`--mono` is specified, this input has no
      effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the generated saw wave. Effects will be applied in the order they are
      specified in this input.

.. organic:function:: oscillator
   :return: audio source

   .. organic:input:: frequency
      :type: number

   .. organic:input:: waveform
      :type: number
      :fillable: phase ~ number

   Generates a custom oscillator with the specified :organic:code:`waveform` and :organic:code:`frequency`. The fillable
   value :organic:code:`phase`, which is a number between :organic:mono:`0` and :organic:code:`tau`, can be used in the
   :organic:code:`waveform` input to return a waveform that is properly synchronized with the phase of the resulting
   audio source.

   **Optional Inputs**

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the generated wave. Any number greater than or equal to
      :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the generated wave. Valid values are in the range from
      :organic:mono:`-1` to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and
      :organic:mono:`1` sends all output to the right speaker. If :option:`--mono` is specified, this input has no
      effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the generated wave. Effects will be applied in the order they are
      specified in this input.

.. organic:function:: noise
   :return: audio source

   Generates white noise.

   **Optional Inputs**

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the generated noise. Any number greater than or equal to
      :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the generated noise. Valid values are in the range from
      :organic:mono:`-1` to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and
      :organic:mono:`1` sends all output to the right speaker. If :option:`--mono` is specified, this input has no
      effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the generated noise. Effects will be applied in the order they are
      specified in this input.

.. organic:function:: sample
   :return: audio source

   .. organic:input:: file
      :type: string

   Plays back the contents of the specified audio file. Currently, this function supports WAV and MP3 files.

   **Optional Inputs**

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the sample. Any number greater than or equal to
      :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the sample. Valid values are in the range from :organic:mono:`-1`
      to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and :organic:mono:`1` sends
      all output to the right speaker. If :option:`--mono` is specified, this input has no effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the sample. Effects will be applied in the order they are specified in
      this input.

   .. organic:input:: start
      :type: number
      :default: :organic:code:`0`

      Use this input to specify the start position of the sample within the audio file, in milliseconds. If
      :organic:code:`start` is greater than the length of the file, it will wrap around to :organic:mono:`0`, similar to
      the behavior of :organic:code:function:`modulo`.

   .. organic:input:: length
      :type: number
      :default: :organic:code:`0`

      Use this input to set the length of time for which the sample plays before stopping. If :organic:code:`length` is
      equal to :organic:mono:`0`, the sample will stop when the specified file ends. If :organic:code:`offset + length`
      is less than the length of the specified file, the sample will be cut short. If :organic:code:`offset + length` is
      greater than the length of the specified file, the remaining time will be filled with silence.

.. organic:function:: granulate
   :return: audio source

   .. organic:input:: sample
      :type: string

   .. organic:input:: grains
      :type: numbers

   .. organic:input:: length
      :type: number

   Performs `granular synthesis <https://en.wikipedia.org/wiki/Granular_synthesis>`__, using the audio file specified in
   the :organic:code:`sample` input as the source, and a number of grains equal to :organic:code:`grains`, each with a
   length of :organic:code:`length` milliseconds. This synthesis technique splits the audio file into a series of short
   segments, known as grains, playing them back randomly and overlapping each other. When used creatively, this can turn
   a mundane audio sample into an unique, expressive ambient sound.

   **Optional Inputs**

   .. organic:input:: shape
      :type: number
      :default: :organic:code:`1`
      :fillable: position ~ number

      Use this input to control the amplitude of each grain over the course of its lifetime. The fillable value
      :organic:code:`position`, which is a number between :organic:mono:`0` and :organic:mono:`1`, can be used in this
      input to properly generate the grain shape regardless of its length.

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the generated audio. Any number greater than or equal to
      :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the generated audio. Valid values are in the range from
      :organic:mono:`-1` to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and
      :organic:mono:`1` sends all output to the right speaker. If :option:`--mono` is specified, this input has no
      effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the generated audio. Effects will be applied in the order they are
      specified in this input.

.. organic:function:: input
   :return: audio source

   Plays back the audio from an input source (for example, a microphone) in real time. Uses the default input source
   selected in the system audio settings.

   **Optional Inputs**

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the input audio. Any number greater than or equal to
      :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the input audio. Valid values are in the range from
      :organic:mono:`-1` to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and
      :organic:mono:`1` sends all output to the right speaker. If :option:`--mono` is specified, this input has no
      effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the input audio. Effects will be applied in the order they are specified
      in this input.

.. organic:function:: group
   :return: audio source

   .. organic:input:: sources
      :type: list of audio source

   Creates a composite audio source from the specified sources. Inputs to this function will be applied to the group as
   a whole, so any existing inputs on the specified sources will still be applied to those sources.

   **Optional Inputs**

   .. organic:input:: volume
      :type: number
      :default: :organic:code:`1`

      Use this input to increase or decrease the volume of the group. Any number greater than or equal to
      :organic:mono:`0` is valid, but extremely high volume values can be dangerous or otherwise undesirable.

   .. organic:input:: pan
      :type: number
      :default: :organic:code:`0`

      Use this input to control the stereo balance of the group. Valid values are in the range from :organic:mono:`-1`
      to :organic:mono:`1`, where :organic:mono:`-1` sends all output to the left speaker and :organic:mono:`1` sends
      all output to the right speaker. If :option:`--mono` is specified, this input has no effect.

   .. organic:input:: effects
      :type: list of effect
      :default: :organic:code:`[]`

      Use this input to apply audio effects to the group. Effects will be applied in the order they are specified in
      this input.

-------
Effects
-------

These functions are used to manipulate the output of an audio source after it is created. They operate on the
:term:`audio samples <audio sample>` generated by an audio source, so any given effect can be applied to any audio
source regardless of the function that created it or the values of its inputs.

.. organic:function:: delay
   :return: effect

   .. organic:input:: delay
      :type: number

   .. organic:input:: feedback
      :type: number

   Applies a delay effect to the target audio source, creating repeated copies of the input audio at a specified
   interval. The :organic:code:`delay` input, specified in milliseconds, defines the length of time before an audio
   sample is repeated. The :organic:code:`feedback` input, specified as a ratio between :organic:mono:`0` and
   :organic:mono:`1`, defines the volume of each delayed sample relative to its original sample. A
   :organic:code:`feedback` of :organic:mono:`0` would result in no audible delay, and a :organic:code:`feedback` closer
   to :organic:mono:`1` would cause the input audio to repeat many times before fully decaying. Note that specifying a
   :organic:code:`feedback` equal to :organic:mono:`1` is not recommended, as it will cause the delayed copies to never
   decay, resulting in a sound that steadily increases in volume over time.

   **Optional Inputs**

   .. organic:input:: mix
      :type: number
      :default: :organic:code:`1`

      Use this input to control the overall volume of the delayed samples, regardless of the value of
      :organic:code:`feedback`.

.. organic:function:: comb
   :return: effect

   .. organic:input:: delay
      :type: number

   .. organic:input:: feedback
      :type: number

   Applies a `comb filter <https://en.wikipedia.org/wiki/Comb_filter>`__ to the target audio source. This is similar to
   a delay effect, although comb filters are better suited for shorter delays that result in timbral effects, rather
   than longer delays that result in audibly repeated audio. The :organic:code:`delay` input, specified in milliseconds,
   defines the length of time before an audio sample is repeated. The :organic:code:`feedback` input, specified as a
   ratio between :organic:mono:`0` and :organic:mono:`1`, defines the volume of each delayed sample relative to its
   original sample. A :organic:code:`feedback` of :organic:mono:`0` would result in no audible filtering, and a
   :organic:code:`feedback` closer to :organic:mono:`1` would result in a harsher metallic effect. Note that specifying
   a :organic:code:`feedback` equal to :organic:mono:`1` is not recommended, as it will cause the effect to stack
   without decay, resulting in a sound that steadily increases in volume over time.

   **Optional Inputs**

   .. organic:input:: mix
      :type: number
      :default: :organic:code:`1`

      Use this input to control the overall volume of the delayed samples, regardless of the value of
      :organic:code:`feedback`.

.. organic:function:: all-pass
   :return: effect

   .. organic:input:: delay
      :type: number

   .. organic:input:: feedback
      :type: number

   Applies an `all-pass filter <https://en.wikipedia.org/wiki/All-pass_filter>`__ to the target audio source. This is
   similar to a comb filter, but the resulting effect is less metallic. The :organic:code:`delay` input, specified in
   milliseconds, defines the length of time before an audio sample is repeated. The :organic:code:`feedback` input,
   specified as a ratio between :organic:mono:`0` and :organic:mono:`1`, defines the volume of each delayed sample
   relative to its original sample. A :organic:code:`feedback` of :organic:mono:`0` would result in no audible
   filtering, and a :organic:code:`feedback` closer to :organic:mono:`1` would result in a stronger phasing effect. Note
   that specifying a :organic:code:`feedback` equal to :organic:mono:`1` is not recommended, as it will cause the effect
   to stack without decay, resulting in a sound that steadily increases in volume over time.

   **Optional Inputs**

   .. organic:input:: mix
      :type: number
      :default: :organic:code:`1`

      Use this input to control the ratio of filtered audio to original audio. A value of :organic:mono:`0` would result
      in only the original audio being played, and a value of :organic:mono:`1` would result in only the filtered audio
      being played.

.. organic:function:: low-pass
   :return: effect

   .. organic:input:: threshold
      :type: number

   Applies a `low-pass filter <https://en.wikipedia.org/wiki/Low-pass_filter>`__ to the target audio source. A low-pass
   filter reduces the higher frequencies and overtones in a sound, making it sound more muffled or subdued. The
   :organic:code:`threshold` input defines the maximum frequency in Hz that is allowed to pass through the filter.

.. organic:function:: reverb
   :return: effect

   .. organic:input:: length
      :type: number

   Applies a `reverb effect <https://en.wikipedia.org/wiki/Reverb_effect>`__ to the target audio source, simulating the
   effect of a large room with prolonged echoes. The :organic:code:`length` input defines the length of the echoes
   resulting from an initial sound.

   **Optional Inputs**

   .. organic:input:: mix
      :type: number
      :default: :organic:code:`1`

      Use this input to control the ratio of echoes to original audio. A value of :organic:mono:`0` would result in only
      the original audio being played, and a value of :organic:mono:`1` would result in only the echoes being played.

.. organic:function:: decimate
   :return: effect

   .. organic:input:: samples
      :type: number

   Reduces the audio resolution of the target audio source by holding samples past their original length, skipping the
   samples in between. The input :organic:code:`samples` specifies how many samples should be skipped while holding an
   earlier sample. For example, if :organic:code:`samples` evaluates to :organic:mono:`4`, the target audio source will
   output every 4th sample, each held for a duration of :organic:mono:`4` samples.

.. organic:function:: distort
   :return: effect

   .. organic:input:: amount
      :type: number

   Distorts the target audio source, making it harsher and more complex by adding harmonics that were not present in the
   original sound. Note that this also typically increases the perceived volume of the sound.

   **Optional Inputs**

   .. organic:input:: type
      :type: :organic:code:`hard-clip` | :organic:code:`soft-clip` | :organic:code:`hard-fold` |
             :organic:code:`soft-fold`
      :default: :organic:code:`soft-clip`

      Use this input to control the method of distortion, which affects the timbre and warmth of the resulting audio.
      See :ref:`distort-type` for details on the constants used in this input.

.. organic:function:: effect-group
   :return: effect

   .. organic:input:: effects
      :type: list of effect

   Creates a composite audio effect from the specified effects. Inputs to this function will be applied to the group as
   a whole, so any existing inputs on the specified effects will still be applied to those effects.

   **Optional Inputs**

   .. organic:input:: mix
      :type: number
      :default: :organic:code:`1`

      Use this input to control the ratio of effects to original audio. A value of :organic:mono:`0` would result in
      only the original audio being played, and a value of :organic:mono:`1` would result in only the composite effect
      being played.

-----------------
Special Functions
-----------------

These functions do not fall into another category, either due to their usage or their effect on the output of a program.

.. organic:function:: include

   This function allows you to include the contents of another Organic program file in the current program. You can
   include more than one Organic program using multiple :organic:code:function:`include` instructions, however all
   includes must be placed before any other instructions in the program. The :organic:code:function:`include` function
   is not used like a normal function; it is written with the desired file path written as a string directly in the
   function's parentheses. For example:

   .. code-block::

      include("another-file.organic")
