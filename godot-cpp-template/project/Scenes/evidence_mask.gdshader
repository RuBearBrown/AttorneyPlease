shader_type canvas_item;

// The closed and revealed faces share a folder outline but occupy different atlas cells.
uniform vec4 closed_region;
uniform vec4 open_region;

float folder_edge(vec2 p, vec2 extent, float radius) {
	// Square spine on the left, rounded corners on the right.
	vec2 edge = vec2(p.x, abs(p.y - extent.y * 0.5)) - vec2(extent.x, extent.y * 0.5) + radius;
	return length(max(edge, vec2(0.0))) + min(max(edge.x, edge.y), 0.0) - radius;
}

void fragment() {
	vec2 pixel = UV / TEXTURE_PIXEL_SIZE;
	vec2 offset = pixel - open_region.xy;
	bool opened = all(greaterThanEqual(offset, vec2(0.0))) && all(lessThan(offset, open_region.zw));
	vec4 region = opened ? open_region : closed_region;
	// Map the one-pixel variations in crop size onto the same outline.
	vec2 p = (pixel - region.xy) / region.zw * vec2(341.0, 420.0);
	float body = folder_edge(p, vec2(325.0, 418.0), 17.0);
	float tab = folder_edge(p, vec2(339.0, 143.0), 14.0);
	float edge = max(1.5 - p.x, max(1.5 - p.y, min(body, tab)));
	float feather = max(0.5 * fwidth(edge), 0.5);
	// The shredder also draws an untextured blade with this material.
	if (TEXTURE_PIXEL_SIZE.x < 1.0) {
		COLOR.a *= 1.0 - smoothstep(-feather, feather, edge);
	}
}
