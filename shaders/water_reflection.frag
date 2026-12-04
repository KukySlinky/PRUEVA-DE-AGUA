precision mediump float;

varying vec2 v_uv;
uniform float u_time;
uniform sampler2D u_normalMap;

// Altura del horizonte (0.0 = abajo, 1.0 = arriba, 0.5 = mitad)
#define HORIZON 0.42

// Cielo: claro en el horizonte, azul intenso arriba, con un sol suave
vec3 getSky(vec2 p, float disk) {
    float h = clamp((p.y - HORIZON) / (1.0 - HORIZON), 0.0, 1.0);
    vec3 sky = mix(vec3(0.72, 0.86, 0.95), vec3(0.16, 0.42, 0.78), sqrt(h));

    vec2 d = vec2((p.x - 0.5) * 1.77, p.y - (HORIZON + 0.22));
    float dist = length(d);
    float sun = 1.0 - smoothstep(0.035, 0.045, dist);
    float glow = clamp(1.0 - dist * 2.5, 0.0, 1.0);
    sky += vec3(1.0, 0.9, 0.65) * (sun * disk + glow * glow * 0.45);
    return sky;
}

void main() {
    if (v_uv.y >= HORIZON) {
        gl_FragColor = vec4(getSky(v_uv, 1.0), 1.0);
    } else {
        // Perspectiva: entre mas cerca del horizonte, mas lejos esta el agua
        float depth = HORIZON - v_uv.y;
        float z = 0.25 / (depth + 0.02);
        vec2 world = vec2((v_uv.x - 0.5) * 1.77 * z, z);

        vec2 uv1 = world * 0.55 + vec2(u_time * 0.04, u_time * 0.09);
        vec2 uv2 = world * 0.90 - vec2(u_time * 0.06, u_time * 0.05);
        vec3 n1 = texture2D(u_normalMap, uv1).rgb;
        vec3 n2 = texture2D(u_normalMap, uv2).rgb;
        vec2 wave = n1.xy + n2.xy - vec2(1.0, 1.0);

        // Las olas se suavizan a lo lejos para evitar parpadeo
        float near = smoothstep(0.0, 0.18, depth);
        wave *= near * 2.5;

        // Reflejo del cielo y del sol, distorsionado por las olas
        vec2 mirror = vec2(v_uv.x + wave.x * 0.08,
                           HORIZON + depth + wave.y * 0.15);
        vec3 reflection = getSky(mirror, 0.0);

        // Color del agua: turquesa de cerca, azul profundo a lo lejos
        vec3 water = mix(vec3(0.02, 0.22, 0.38), vec3(0.03, 0.40, 0.48), near);
        water += vec3(0.05, 0.12, 0.12) * (wave.x + wave.y);


        // Se refleja mas cerca del horizonte
        float fresnel = mix(0.80, 0.30, clamp(depth / HORIZON, 0.0, 1.0));
        vec3 color = mix(water, reflection, fresnel);

        // Destellos del sol sobre las olas
        float path = clamp(1.0 - abs((v_uv.x - 0.5) * 1.77 + wave.x * 0.35) * 5.0, 0.0, 1.0);
        float spark = smoothstep(0.02, 0.22, wave.y);
        color += vec3(1.0, 0.92, 0.70) * path * spark * 0.75;

        // Bruma en la linea del horizonte
        float haze = 1.0 - smoothstep(0.0, 0.06, depth);
        color = mix(color, getSky(vec2(v_uv.x, HORIZON), 0.0), haze);

        gl_FragColor = vec4(color, 1.0);
    }
}
