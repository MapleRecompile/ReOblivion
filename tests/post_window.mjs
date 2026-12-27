// Run local post-window Wasm fixtures serially. Each test gets a fresh
// instance, since the fixtures write synthetic objects into guest memory.
import {execFileSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';

const cwd=fileURLToPath(new URL('../',import.meta.url));
const build=process.argv[2]??'build/post';
const groups={
  driver:'dispatch_window',
  menus:'aot_switches aot_virtuals aot_callbacks cell_filters menu_tiles schedule conditions loading_forms save_file_mode save_header save_depth save_extra_data save_menus effect_order equipment_types inventory_sort list_comparators',
  animation:'controllers blend_accum palette bone_lod morph_stream timed_offsets actor_pair_selector transform_range spline_transform controller_ticks sequence_poses',
  geometry:'vertex_channels vertex_converters geometry_submit component_widths additional_geometry mesh_variants skin_stream packed_stream scene_lists scene_clones property_clones extra_clones',
  streams:'reader_release mesh_factories file_version stream_registration memory_io stream_indices face_arrays facegen_stat archive_array array_elements furniture_stream',
  effects:'alpha_compare shader_parameters material_stream particle_scene particle_data fallback_textures target_parameters texture_buffer scene_delta distance_scale screen_data_type secondary_pass scene_pass scene_dispatch visible_nodes shader_accumulator d3dx_rotation fmod',
  physics:'collision_shapes rigid_stream rigid_release list_children capsule motion_methods convex collision_visit blend_collision blend_rotation game_filter pair_listener agent_bridge agent_heap specialized_agents agent_sectors constraint_factory constraint_data simple_phantom character_proxy controller_state closest_point body_contacts trap_contacts world_timer mopp_query narrow_phase triangle_ray box_ray box_spheres exterior_bounds exterior_entry exterior_stream heightfield mesh_sections compound_support simplex_pairs simplex_size probe_origins contact_directions',
};
let count=0;
function run(name,...args) {
  console.log('Running',name,...args);
  execFileSync(process.execPath,['tests/host/'+name+'.mjs',build,...args],{cwd,stdio:'inherit'});
  count++;
}
for (const address of ['0x965270','0x962120']) run('copy',address);
for (const [name,group] of Object.entries(groups)) {
  console.log('Checking',name);
  for (const fixture of group.split(' ')) run(fixture);
}
console.log(count,'post-window Wasm fixtures passed');
