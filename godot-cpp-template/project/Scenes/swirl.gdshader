shader_type canvas_item;
// Balatro-style domain-warped polar swirl. Crimson / mahogany / navy-indigo.
// main.gd feeds `aspect` (width / height) on every resize.

uniform vec4 colour_1 : source_color = vec4(0.55, 0.50, 0.40, 1.0); // muted parchment beige
uniform vec4 colour_2 : source_color = vec4(0.16, 0.24, 0.23, 1.0); // game board slate-teal
uniform vec4 colour_3 : source_color = vec4(0.08, 0.12, 0.12, 1.0); // deep shadow teal
uniform float spin_speed = 1.0;
uniform float spin_amount = 0.25;
uniform float contrast = 2.0;
uniform float pixel_size = 520.0;  // pixelation (higher = finer)
uniform float aspect = 1.7778;
uniform float vignette = 0.55;

void fragment() {
	// Pixelate and centre, aspect corrected.
	vec2 p = floor(UV * pixel_size) / pixel_size;
	vec2 uv = (p - 0.5) * vec2(aspect, 1.0);

	float uv_len = length(uv);
	float spin_ease = 0.5;
	float speed = (TIME * spin_speed * 0.2 * spin_ease) + 302.2;
	float angle = atan(uv.y, uv.x) + speed
		- spin_ease * 20.0 * (spin_amount * uv_len + (1.0 - spin_amount));
	uv = vec2(uv_len * cos(angle), uv_len * sin(angle));

	// Domain warp.
	uv *= 30.0;
	float t = TIME * spin_speed;
	vec2 uv2 = vec2(uv.x + uv.y);
	for (int i = 0; i < 5; i++) {
		uv2 += sin(max(uv.x, uv.y)) + uv;
		uv += 0.5 * vec2(
			cos(5.1123314 + 0.353 * uv2.y + t * 0.131121),
			sin(uv2.x - 0.113 * t));
		uv -= cos(uv.x + uv.y) - sin(uv.x * 0.711 - uv.y);
	}

	float contrast_mod = 0.25 * contrast + 0.5 * spin_amount + 1.2;
	float paint = min(2.0, max(0.0, length(uv) * 0.035 * contrast_mod));
	float c1 = max(0.0, 1.0 - contrast_mod * abs(1.0 - paint));
	float c2 = max(0.0, 1.0 - contrast_mod * abs(paint));
	float c3 = 1.0 - min(1.0, c1 + c2);

	float base = 0.3 / contrast;
	vec4 col = base * colour_1
		+ (1.0 - base) * (colour_1 * c1 + colour_2 * c2 + colour_3 * c3);

	// Dark vignette so the UI reads cleanly.
	float v = smoothstep(0.35, 1.15, length((UV - 0.5) * vec2(aspect * 0.8, 1.0)));
	col.rgb *= 1.0 - vignette * v;
	col.a = 1.0;
	COLOR = col;
}
