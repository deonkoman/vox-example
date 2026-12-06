#version 460

out vec2 interpolated_uvs;

uniform vec3 bb_position;
uniform mat4 v_matrix;
uniform mat4 p_matrix;

void main()
{
	int vert_index = gl_VertexID % 6;
	if (vert_index == 4) vert_index = 2;
	else if (vert_index == 5) vert_index = 1;

	vec3 bb_view_position = (v_matrix * vec4(bb_position, 1.0)).xyz;
	
	vec2 offset = vec2(-1.0, -1.0);
	
	if ((vert_index & 1) > 0) offset.x = 1.0;
	if ((vert_index & 2) > 0) offset.y = 1.0;
	
	bb_view_position.xy += offset * 0.5;
	
	interpolated_uvs = offset * 0.5 + 0.5;
	
	gl_Position = vec4(p_matrix * vec4(bb_view_position, 1.0));
}