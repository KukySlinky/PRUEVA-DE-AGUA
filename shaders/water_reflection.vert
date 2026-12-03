attribute vec3 aPosition;
attribute vec2 aTexCoord;
varying vec2 v_uv;

void main() {
    gl_Position = vec4(aPosition, 1.0);
    v_uv = aTexCoord;
}
