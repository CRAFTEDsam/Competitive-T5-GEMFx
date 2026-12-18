#pragma once

namespace components::graphics
{
	// True while the ct5 menu is open on the Graphics tab and the player wants to see the picture
	// without the pause screen's dimming, so GemFX changes can be judged while editing.
	bool hide_pause_dim();
}
