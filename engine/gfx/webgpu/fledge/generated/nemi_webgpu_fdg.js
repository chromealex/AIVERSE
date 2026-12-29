// Made by tools/fledge/generate.py from engine/gfx/webgpu/fledge. Do not edit.
// JavaScript that the C next to this file calls: a library for Emscripten, made by `fledge build --target
// wasm32-emscripten` (spec/interop.md). Give it to emcc when it links: --js-library THIS.js
addToLibrary({
	$nemi_webgpu_fdg_js__deps: ["nemi_webgpu_fdg_js_scratch", "nemi_webgpu_fdg_js_str", "nemi_webgpu_fdg_js_arr", "nemi_webgpu_fdg_js_flush", "nemi_webgpu_fdg_js_enter", "nemi_webgpu_fdg_js_leave"],
	$nemi_webgpu_fdg_js: "{}",
	// set when the program starts: the objects that C has handles of, and the functions it calls with them
	$nemi_webgpu_fdg_js__postset: () => `nemi_webgpu_fdg_js = (${nemi_webgpu_fdg_js_make})();`,
	nemi_webgpu_fdg_js_release__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_js_release: p => nemi_webgpu_fdg_js.release(p),
	nemi_webgpu_fdg_js_keep__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_js_keep: p => nemi_webgpu_fdg_js.keep(p),
	nemi_webgpu_fdg_js_memory__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_js_memory: (p, n) => nemi_webgpu_fdg_js.memory(p, n),
	nemi_webgpu_fdg_fdg_js_global__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_global: (a0, n0) => nemi_webgpu_fdg_js.fdg_js_global(a0, n0),
	nemi_webgpu_fdg_fdg_js_get__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_get: (a0, a1, n1) => nemi_webgpu_fdg_js.fdg_js_get(a0, a1, n1),
	nemi_webgpu_fdg_fdg_js_get_num__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_get_num: (a0, a1, n1) => nemi_webgpu_fdg_js.fdg_js_get_num(a0, a1, n1),
	nemi_webgpu_fdg_fdg_js_get_str__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_get_str: (a0, a1, n1) => nemi_webgpu_fdg_js.fdg_js_get_str(a0, a1, n1),
	nemi_webgpu_fdg_fdg_js_get_bool__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_get_bool: (a0, a1, n1) => nemi_webgpu_fdg_js.fdg_js_get_bool(a0, a1, n1),
	nemi_webgpu_fdg_fdg_js_set__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_set: (a0, a1, n1, a2) => nemi_webgpu_fdg_js.fdg_js_set(a0, a1, n1, a2),
	nemi_webgpu_fdg_fdg_js_set_num__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_set_num: (a0, a1, n1, a2) => nemi_webgpu_fdg_js.fdg_js_set_num(a0, a1, n1, a2),
	nemi_webgpu_fdg_fdg_js_set_str__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_set_str: (a0, a1, n1, a2, n2) => nemi_webgpu_fdg_js.fdg_js_set_str(a0, a1, n1, a2, n2),
	nemi_webgpu_fdg_fdg_js_call__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_call: (a0, a1, n1, a2, n2) => nemi_webgpu_fdg_js.fdg_js_call(a0, a1, n1, a2, n2),
	nemi_webgpu_fdg_fdg_js_new__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_new: (a0, a1, n1) => nemi_webgpu_fdg_js.fdg_js_new(a0, a1, n1),
	nemi_webgpu_fdg_fdg_js_apply__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_apply: (a0, a1, n1) => nemi_webgpu_fdg_js.fdg_js_apply(a0, a1, n1),
	nemi_webgpu_fdg_fdg_js_str__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_str: (a0, n0) => nemi_webgpu_fdg_js.fdg_js_str(a0, n0),
	nemi_webgpu_fdg_fdg_js_to_str__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_to_str: (a0) => nemi_webgpu_fdg_js.fdg_js_to_str(a0),
	nemi_webgpu_fdg_fdg_js_to_bool__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_to_bool: (a0) => nemi_webgpu_fdg_js.fdg_js_to_bool(a0),
	nemi_webgpu_fdg_fdg_js_typeof__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_typeof: (a0) => nemi_webgpu_fdg_js.fdg_js_typeof(a0),
	nemi_webgpu_fdg_fdg_js_length__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_length: (a0) => nemi_webgpu_fdg_js.fdg_js_length(a0),
	nemi_webgpu_fdg_fdg_js_at__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_at: (a0, a1) => nemi_webgpu_fdg_js.fdg_js_at(a0, a1),
	nemi_webgpu_fdg_fdg_js_object__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_object: () => nemi_webgpu_fdg_js.fdg_js_object(),
	nemi_webgpu_fdg_fdg_js_list__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_list: (a0, n0) => nemi_webgpu_fdg_js.fdg_js_list(a0, n0),
	nemi_webgpu_fdg_fdg_js_parse__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_parse: (a0, n0) => nemi_webgpu_fdg_js.fdg_js_parse(a0, n0),
	nemi_webgpu_fdg_fdg_js_callback__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_callback: (a0) => nemi_webgpu_fdg_js.fdg_js_callback(a0),
	nemi_webgpu_fdg_fdg_js_then__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_js_then: (a0, a1, a2) => nemi_webgpu_fdg_js.fdg_js_then(a0, a1, a2),
	nemi_webgpu_fdg_fdg_gpu_gpu__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_gpu: () => nemi_webgpu_fdg_js.fdg_gpu_gpu(),
	nemi_webgpu_fdg_fdg_gpu_preferred_format__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_preferred_format: () => nemi_webgpu_fdg_js.fdg_gpu_preferred_format(),
	nemi_webgpu_fdg_fdg_gpu_bind_group_entry__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_bind_group_entry: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_bind_group_entry(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_buffer_binding__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_buffer_binding: (a0) => nemi_webgpu_fdg_js.fdg_gpu_buffer_binding(a0),
	nemi_webgpu_fdg_fdg_gpu_buffer_descriptor__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_buffer_descriptor: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_buffer_descriptor(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_pipeline_layout_descriptor__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_pipeline_layout_descriptor: (a0, n0) => nemi_webgpu_fdg_js.fdg_gpu_pipeline_layout_descriptor(a0, n0),
	nemi_webgpu_fdg_fdg_gpu_query_set_descriptor__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_query_set_descriptor: (a0, n0, a1) => nemi_webgpu_fdg_js.fdg_gpu_query_set_descriptor(a0, n0, a1),
	nemi_webgpu_fdg_fdg_gpu_shader_module_descriptor__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_shader_module_descriptor: (a0, n0) => nemi_webgpu_fdg_js.fdg_gpu_shader_module_descriptor(a0, n0),
	nemi_webgpu_fdg_fdg_gpu_gpu_request_adapter_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_gpu_request_adapter_all: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_gpu_request_adapter_all(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_adapter_features__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_adapter_features: (a0) => nemi_webgpu_fdg_js.fdg_gpu_adapter_features(a0),
	nemi_webgpu_fdg_fdg_gpu_adapter_limits__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_adapter_limits: (a0) => nemi_webgpu_fdg_js.fdg_gpu_adapter_limits(a0),
	nemi_webgpu_fdg_fdg_gpu_adapter_info__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_adapter_info: (a0) => nemi_webgpu_fdg_js.fdg_gpu_adapter_info(a0),
	nemi_webgpu_fdg_fdg_gpu_adapter_request_device_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_adapter_request_device_all: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_adapter_request_device_all(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_adapter_info_vendor__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_adapter_info_vendor: (a0) => nemi_webgpu_fdg_js.fdg_gpu_adapter_info_vendor(a0),
	nemi_webgpu_fdg_fdg_gpu_adapter_info_architecture__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_adapter_info_architecture: (a0) => nemi_webgpu_fdg_js.fdg_gpu_adapter_info_architecture(a0),
	nemi_webgpu_fdg_fdg_gpu_adapter_info_description__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_adapter_info_description: (a0) => nemi_webgpu_fdg_js.fdg_gpu_adapter_info_description(a0),
	nemi_webgpu_fdg_fdg_gpu_buffer_map_async__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_buffer_map_async: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_buffer_map_async(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_buffer_get_mapped_range__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_buffer_get_mapped_range: (a0) => nemi_webgpu_fdg_js.fdg_gpu_buffer_get_mapped_range(a0),
	nemi_webgpu_fdg_fdg_gpu_buffer_unmap__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_buffer_unmap: (a0) => nemi_webgpu_fdg_js.fdg_gpu_buffer_unmap(a0),
	nemi_webgpu_fdg_fdg_gpu_buffer_destroy__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_buffer_destroy: (a0) => nemi_webgpu_fdg_js.fdg_gpu_buffer_destroy(a0),
	nemi_webgpu_fdg_fdg_gpu_canvas_context_configure__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_canvas_context_configure: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_canvas_context_configure(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_canvas_context_get_current_texture__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_canvas_context_get_current_texture: (a0) => nemi_webgpu_fdg_js.fdg_gpu_canvas_context_get_current_texture(a0),
	nemi_webgpu_fdg_fdg_gpu_command_encoder_begin_render_pass__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_command_encoder_begin_render_pass: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_command_encoder_begin_render_pass(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_command_encoder_begin_compute_pass__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_command_encoder_begin_compute_pass: (a0) => nemi_webgpu_fdg_js.fdg_gpu_command_encoder_begin_compute_pass(a0),
	nemi_webgpu_fdg_fdg_gpu_command_encoder_begin_compute_pass_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_command_encoder_begin_compute_pass_all: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_command_encoder_begin_compute_pass_all(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_command_encoder_copy_buffer_to_buffer_source_offset_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_command_encoder_copy_buffer_to_buffer_source_offset_all: (a0, a1, a2, a3, a4, a5) => nemi_webgpu_fdg_js.fdg_gpu_command_encoder_copy_buffer_to_buffer_source_offset_all(a0, a1, a2, a3, a4, a5),
	nemi_webgpu_fdg_fdg_gpu_command_encoder_copy_texture_to_buffer__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_command_encoder_copy_texture_to_buffer: (a0, a1, a2, a3) => nemi_webgpu_fdg_js.fdg_gpu_command_encoder_copy_texture_to_buffer(a0, a1, a2, a3),
	nemi_webgpu_fdg_fdg_gpu_command_encoder_resolve_query_set__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_command_encoder_resolve_query_set: (a0, a1, a2, a3, a4, a5) => nemi_webgpu_fdg_js.fdg_gpu_command_encoder_resolve_query_set(a0, a1, a2, a3, a4, a5),
	nemi_webgpu_fdg_fdg_gpu_command_encoder_finish__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_command_encoder_finish: (a0) => nemi_webgpu_fdg_js.fdg_gpu_command_encoder_finish(a0),
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_set_pipeline__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_set_pipeline: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_compute_pass_encoder_set_pipeline(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_dispatch_workgroups_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_dispatch_workgroups_all: (a0, a1, a2, a3) => nemi_webgpu_fdg_js.fdg_gpu_compute_pass_encoder_dispatch_workgroups_all(a0, a1, a2, a3),
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_end__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_end: (a0) => nemi_webgpu_fdg_js.fdg_gpu_compute_pass_encoder_end(a0),
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_set_bind_group__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_set_bind_group: (a0, a1, a2) => nemi_webgpu_fdg_js.fdg_gpu_compute_pass_encoder_set_bind_group(a0, a1, a2),
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_set_bind_group_dynamic_offsets_data__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_compute_pass_encoder_set_bind_group_dynamic_offsets_data: (a0, a1, a2, a3, n3, a4, a5) => nemi_webgpu_fdg_js.fdg_gpu_compute_pass_encoder_set_bind_group_dynamic_offsets_data(a0, a1, a2, a3, n3, a4, a5),
	nemi_webgpu_fdg_fdg_gpu_device_features__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_features: (a0) => nemi_webgpu_fdg_js.fdg_gpu_device_features(a0),
	nemi_webgpu_fdg_fdg_gpu_device_limits__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_limits: (a0) => nemi_webgpu_fdg_js.fdg_gpu_device_limits(a0),
	nemi_webgpu_fdg_fdg_gpu_device_queue__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_queue: (a0) => nemi_webgpu_fdg_js.fdg_gpu_device_queue(a0),
	nemi_webgpu_fdg_fdg_gpu_device_lost__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_lost: (a0) => nemi_webgpu_fdg_js.fdg_gpu_device_lost(a0),
	nemi_webgpu_fdg_fdg_gpu_device_set_onuncapturederror__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_set_onuncapturederror: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_set_onuncapturederror(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_buffer__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_buffer: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_buffer(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_texture__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_texture: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_texture(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_sampler_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_sampler_all: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_sampler_all(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_bind_group_layout__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_bind_group_layout: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_bind_group_layout(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_pipeline_layout__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_pipeline_layout: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_pipeline_layout(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_bind_group__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_bind_group: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_bind_group(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_shader_module__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_shader_module: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_shader_module(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_compute_pipeline__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_compute_pipeline: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_compute_pipeline(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_render_pipeline__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_render_pipeline: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_render_pipeline(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_device_create_command_encoder__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_command_encoder: (a0) => nemi_webgpu_fdg_js.fdg_gpu_device_create_command_encoder(a0),
	nemi_webgpu_fdg_fdg_gpu_device_create_query_set__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_device_create_query_set: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_device_create_query_set(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_queue_submit__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_queue_submit: (a0, a1, n1) => nemi_webgpu_fdg_js.fdg_gpu_queue_submit(a0, a1, n1),
	nemi_webgpu_fdg_fdg_gpu_queue_on_submitted_work_done__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_queue_on_submitted_work_done: (a0) => nemi_webgpu_fdg_js.fdg_gpu_queue_on_submitted_work_done(a0),
	nemi_webgpu_fdg_fdg_gpu_queue_write_buffer_object__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_queue_write_buffer_object: (a0, a1, a2, a3) => nemi_webgpu_fdg_js.fdg_gpu_queue_write_buffer_object(a0, a1, a2, a3),
	nemi_webgpu_fdg_fdg_gpu_queue_write_texture_object__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_queue_write_texture_object: (a0, a1, a2, a3, a4) => nemi_webgpu_fdg_js.fdg_gpu_queue_write_texture_object(a0, a1, a2, a3, a4),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_viewport__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_viewport: (a0, a1, a2, a3, a4, a5, a6) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_set_viewport(a0, a1, a2, a3, a4, a5, a6),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_scissor_rect__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_scissor_rect: (a0, a1, a2, a3, a4) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_set_scissor_rect(a0, a1, a2, a3, a4),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_end__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_end: (a0) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_end(a0),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_bind_group__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_bind_group: (a0, a1, a2) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_set_bind_group(a0, a1, a2),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_bind_group_dynamic_offsets_data__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_bind_group_dynamic_offsets_data: (a0, a1, a2, a3, n3, a4, a5) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_set_bind_group_dynamic_offsets_data(a0, a1, a2, a3, n3, a4, a5),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_pipeline__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_pipeline: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_set_pipeline(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_index_buffer__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_index_buffer: (a0, a1, a2, n2) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_set_index_buffer(a0, a1, a2, n2),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_index_buffer_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_index_buffer_all: (a0, a1, a2, n2, a3, a4) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_set_index_buffer_all(a0, a1, a2, n2, a3, a4),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_vertex_buffer__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_vertex_buffer: (a0, a1, a2) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_set_vertex_buffer(a0, a1, a2),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_vertex_buffer_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_set_vertex_buffer_all: (a0, a1, a2, a3, a4) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_set_vertex_buffer_all(a0, a1, a2, a3, a4),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_draw(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw_all: (a0, a1, a2, a3, a4) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_draw_all(a0, a1, a2, a3, a4),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw_indexed__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw_indexed: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_draw_indexed(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw_indexed_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw_indexed_all: (a0, a1, a2, a3, a4, a5) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_draw_indexed_all(a0, a1, a2, a3, a4, a5),
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw_indexed_indirect__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pass_encoder_draw_indexed_indirect: (a0, a1, a2) => nemi_webgpu_fdg_js.fdg_gpu_render_pass_encoder_draw_indexed_indirect(a0, a1, a2),
	nemi_webgpu_fdg_fdg_gpu_render_pipeline_get_bind_group_layout__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_render_pipeline_get_bind_group_layout: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_render_pipeline_get_bind_group_layout(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_texture_create_view__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_texture_create_view: (a0) => nemi_webgpu_fdg_js.fdg_gpu_texture_create_view(a0),
	nemi_webgpu_fdg_fdg_gpu_texture_create_view_all__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_texture_create_view_all: (a0, a1) => nemi_webgpu_fdg_js.fdg_gpu_texture_create_view_all(a0, a1),
	nemi_webgpu_fdg_fdg_gpu_texture_destroy__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_texture_destroy: (a0) => nemi_webgpu_fdg_js.fdg_gpu_texture_destroy(a0),
	nemi_webgpu_fdg_fdg_gpu_uncaptured_error_event_error__deps: ["$nemi_webgpu_fdg_js"],
	nemi_webgpu_fdg_fdg_gpu_uncaptured_error_event_error: (a0) => nemi_webgpu_fdg_js.fdg_gpu_uncaptured_error_event_error(a0),
});

function nemi_webgpu_fdg_js_make() {
	class Exit {} // emcc has its own
	const memory = { get buffer() { return wasmMemory.buffer; } }, enc = new TextEncoder();
	const inst = { exports: {
		fledge_js_scratch: n => _nemi_webgpu_fdg_js_scratch(n),
		fledge_js_str: n => _nemi_webgpu_fdg_js_str(n),
		fledge_js_arr: (n, size) => _nemi_webgpu_fdg_js_arr(n, size),
		fledge_js_flush: () => _nemi_webgpu_fdg_js_flush(),
		fledge_js_enter: () => _nemi_webgpu_fdg_js_enter(),
		fledge_js_leave: () => _nemi_webgpu_fdg_js_leave(),
		get __indirect_function_table() { return wasmTable; },
	} };
	// ---- JavaScript interop (spec/interop.md), pasted into the glue by `fledge build --target wasm32-browser` ----
	// Handles: a `ptr` that JavaScript gives to Fledge is an index into objs; 0 is null and undefined.
	const objs = [undefined], free = [];
	const H = {
		put(o) {
			if (o === undefined || o === null) return 0;
			const i = free.length ? free.pop() : objs.length;
			objs[i] = o;
			return i;
		},
		get: i => objs[i],
		release(i) {
			if (i > 0 && objs[i] !== undefined) {
				objs[i] = undefined;
				free.push(i);
			}
		},
		// the object, and the handle given back
		take(i) {
			const o = objs[i];
			H.release(i);
			return o;
		},
	};
	const dec = new TextDecoder();
	const X = () => inst.exports;
	const VIEW = { i32: Int32Array, u32: Uint32Array, i64: BigInt64Array, u64: BigUint64Array, f64: Float64Array, f32: Float32Array, bool: Uint8Array, i8: Int8Array, u8: Uint8Array, i16: Int16Array, u16: Uint16Array, ptr: Uint32Array };
	const u32 = p => new Uint32Array(memory.buffer, p, 1)[0];
	let all = new Uint8Array(0);
	const F = {
		// all of wasm memory; its buffer is another one after it grew
		bytes: () => all.buffer === memory.buffer ? all : (all = new Uint8Array(memory.buffer)),
		text(p, n) {
			const b = F.bytes();
			p >>>= 0;
			if (n > 24) return dec.decode(b.subarray(p, p + n));
			// names of settings and fields: a decoder takes longer to start than this
			let s = "";
			for (let i = p; i < p + n; i++) {
				if (b[i] > 127) return dec.decode(b.subarray(p, p + n));
				s += String.fromCharCode(b[i]);
			}
			return s;
		},
		// the items of a Fledge array as a typed array over wasm memory, valid until the call returns
		view(t, p, n) {
			const V = VIEW[t];
			if (t === "ptr") return Array.from(new Uint32Array(memory.buffer, p, n), H.get);
			if (p % V.BYTES_PER_ELEMENT) return new V(memory.buffer.slice(p, p + n * V.BYTES_PER_ELEMENT));
			return new V(memory.buffer, p, n);
		},
		// a Fledge str (tn_str: length, then the bytes) and array (tn_arr: length, room, items)
		str(p) {
			const n = u32(p);
			return dec.decode(new Uint8Array(memory.buffer, p + 4, n));
		},
		arr(t, p) {
			const v = new Uint32Array(memory.buffer, p, 3);
			const r = F.view(t, v[2], v[0]);
			return t === "ptr" ? r : r.slice();
		},
		mkstr(s) {
			const b = enc.encode(String(s));
			const p = X().fledge_js_scratch(b.length);
			new Uint8Array(memory.buffer, p, b.length).set(b);
			return X().fledge_js_str(b.length);
		},
		mkarr(t, a) {
			const V = VIEW[t];
			const items = t === "ptr" ? Array.from(a, H.put) : t === "i64" || t === "u64" ? Array.from(a, x => BigInt(x)) : a;
			const p = X().fledge_js_scratch(items.length * V.BYTES_PER_ELEMENT);
			new V(memory.buffer, p, items.length).set(items);
			return X().fledge_js_arr(items.length, V.BYTES_PER_ELEMENT);
		},
		// JavaScript value -> wasm value of a Fledge type; handles made here are listed in tmp
		in(t, v, tmp) {
			switch (t) {
				case "i32": return v | 0;
				case "u32": return v >>> 0;
				case "i8": return v << 24 >> 24;
				case "i16": return v << 16 >> 16;
				case "u8": return v & 255;
				case "u16": return v & 65535;
				case "i64": case "u64": {
					if (typeof v === "bigint") return v;
					// the largest values of the type round up to a number just above it
					const n = BigInt(Math.trunc(Number(v))), top = t === "u64" ? 0xffffffffffffffffn : 0x7fffffffffffffffn;
					return n > top ? top : n;
				}
				case "f64": case "f32": return +v;
				case "bool": return v ? 1 : 0;
				case "ptr": { const h = H.put(v); if (tmp) tmp.push(h); return h; }
				case "str": return F.mkstr(v);
				default: if (t[0] === "[") return F.mkarr(t.slice(1), v);
			}
			throw new TypeError(`fledge: no JavaScript value for ${JSON.stringify(t)}`);
		},
		// wasm value of a Fledge type -> JavaScript value; `own`: a ptr result whose handle JavaScript takes over
		out(t, v, own) {
			switch (t) {
				case "void": return undefined;
				case "u32": return v >>> 0;
				case "i64": return Number(v);
				case "u64": return Number(BigInt.asUintN(64, v));
				case "bool": return v !== 0;
				case "ptr": return own ? H.take(v) : H.get(v);
				case "str": return F.str(v);
				default: if (typeof t === "string" && t[0] === "[") return F.arr(t.slice(1), v);
			}
			return v;
		},
		// calls a Fledge function: handles made for the arguments are let go after it, output is written
		call(fn, ps, r, args, pre) {
			if (dead) throw new Error(`fledge: the program has ended (exit code ${dead.code})`);
			const tmp = [];
			X().fledge_js_enter?.(); // a library
			try {
				const a = ps.map((t, i) => F.in(t, args[i], tmp));
				return F.out(r, fn(...pre, ...a), false);
			} catch (e) {
				if (e instanceof Exit) {
					dead = e;
					throw new Error(`fledge: the program ended with exit code ${e.code}`);
				}
				throw e;
			} finally {
				tmp.forEach(H.release);
				X().fledge_js_flush();
				X().fledge_js_leave?.();
			}
		},
		// a Fledge function value (a pointer to its code and captures) as a JavaScript function, one per value
		fns: new Map(),
		fn(f, ps, r) {
			if (f === 0) return null;
			let g = F.fns.get(f);
			if (!g) {
				g = (...args) => F.call((table ??= X().__indirect_function_table).get(u32(f)), ps, r, args, [f]);
				F.fns.set(f, g);
			}
			return g;
		},
	};
	let dead = null, table = null;
	const builtins = {
		fledge_js_release: p => H.release(p),
		fledge_js_keep: p => H.put(H.get(p)),
		fledge_js_memory: (p, n) => H.put(new Uint8Array(memory.buffer, p >>> 0, n)),
	};
	const j0 = (() => {
		const fdg_js_global = name => globalThis[name];
		const fdg_js_get = (o, k) => o[k];
		const fdg_js_get_num = (o, k) => Number(o[k]);
		const fdg_js_get_str = (o, k) => String(o[k] ?? "");
		const fdg_js_get_bool = (o, k) => !!o[k];
		const fdg_js_set = (o, k, v) => { o[k] = v; };
		const fdg_js_set_num = fdg_js_set;
		const fdg_js_set_str = fdg_js_set;
		const fdg_js_call = (o, m, a) => o[m](...a);
		const fdg_js_new = (c, a) => new c(...a);
		const fdg_js_apply = (f, a) => f(...a);
		const fdg_js_str = s => s;
		const fdg_js_to_str = p => (p === undefined || p === null ? "" : String(p));
		const fdg_js_to_bool = p => !!p;
		const fdg_js_typeof = p => (p === null ? "null" : typeof p);
		const fdg_js_length = p => p?.length ?? 0;
		const fdg_js_at = (p, i) => p[i];
		const fdg_js_object = () => ({});
		const fdg_js_list = a => a;
		const fdg_js_parse = s => JSON.parse(s);
		const fdg_js_callback = f => (...a) => f(a);
		const fdg_js_then = (p, ok, err) => { Promise.resolve(p).then(ok, err); };
		function fdg_js_frames(f) {
			const raf = globalThis.requestAnimationFrame ?? (g => setTimeout(() => g(performance.now()), 16));
			const step = t => { if (f(t)) raf(step); };
			raf(step);
		}
		function fdg_js_read(p, into) {
			const n = Math.min(p.length, into.length);
			into.set(p.subarray ? p.subarray(0, n) : Array.from(p).slice(0, n));
			return n;
		}
		return { fdg_js_global, fdg_js_get, fdg_js_get_num, fdg_js_get_str, fdg_js_get_bool, fdg_js_set, fdg_js_set_num, fdg_js_set_str, fdg_js_call, fdg_js_new, fdg_js_apply, fdg_js_str, fdg_js_to_str, fdg_js_to_bool, fdg_js_typeof, fdg_js_length, fdg_js_at, fdg_js_object, fdg_js_list, fdg_js_parse, fdg_js_callback, fdg_js_then };
	})();
	const j1 = (() => {
		
		
		const fdg_gpu_gpu = () => globalThis.navigator?.gpu;
		const fdg_gpu_preferred_format = () => navigator.gpu.getPreferredCanvasFormat();
		const fdg_gpu_bind_group_entry = (binding, resource) => ({ binding: (binding >>> 0), resource: resource });
		const fdg_gpu_buffer_binding = (buffer) => ({ buffer: buffer });
		const fdg_gpu_buffer_descriptor = (size, usage) => ({ size: size, usage: (usage >>> 0) });
		const fdg_gpu_pipeline_layout_descriptor = (bind_group_layouts) => ({ bindGroupLayouts: bind_group_layouts });
		const fdg_gpu_query_set_descriptor = (type_, count) => ({ type: type_, count: (count >>> 0) });
		const fdg_gpu_shader_module_descriptor = (code) => ({ code: code });
		const fdg_gpu_gpu_request_adapter_all = (o, options) => o.requestAdapter(options);
		const fdg_gpu_adapter_features = o => o.features;
		const fdg_gpu_adapter_limits = o => o.limits;
		const fdg_gpu_adapter_info = o => o.info;
		const fdg_gpu_adapter_request_device_all = (o, descriptor) => o.requestDevice(descriptor);
		const fdg_gpu_adapter_info_vendor = o => o.vendor;
		const fdg_gpu_adapter_info_architecture = o => o.architecture;
		const fdg_gpu_adapter_info_description = o => o.description;
		const fdg_gpu_buffer_map_async = (o, mode) => o.mapAsync((mode >>> 0));
		const fdg_gpu_buffer_get_mapped_range = (o) => o.getMappedRange();
		const fdg_gpu_buffer_unmap = (o) => o.unmap();
		const fdg_gpu_buffer_destroy = (o) => o.destroy();
		const fdg_gpu_canvas_context_configure = (o, configuration) => o.configure(configuration);
		const fdg_gpu_canvas_context_get_current_texture = (o) => o.getCurrentTexture();
		const fdg_gpu_command_encoder_begin_render_pass = (o, descriptor) => o.beginRenderPass(descriptor);
		const fdg_gpu_command_encoder_begin_compute_pass = (o) => o.beginComputePass();
		const fdg_gpu_command_encoder_begin_compute_pass_all = (o, descriptor) => o.beginComputePass(descriptor);
		const fdg_gpu_command_encoder_copy_buffer_to_buffer_source_offset_all = (o, source, source_offset, destination, destination_offset, size) => o.copyBufferToBuffer(source, source_offset, destination, destination_offset, size);
		const fdg_gpu_command_encoder_copy_texture_to_buffer = (o, source, destination, copy_size) => o.copyTextureToBuffer(source, destination, copy_size);
		const fdg_gpu_command_encoder_resolve_query_set = (o, query_set, first_query, query_count, destination, destination_offset) => o.resolveQuerySet(query_set, (first_query >>> 0), (query_count >>> 0), destination, destination_offset);
		const fdg_gpu_command_encoder_finish = (o) => o.finish();
		const fdg_gpu_compute_pass_encoder_set_pipeline = (o, pipeline) => o.setPipeline(pipeline);
		const fdg_gpu_compute_pass_encoder_dispatch_workgroups_all = (o, workgroup_count_x, workgroup_count_y, workgroup_count_z) => o.dispatchWorkgroups((workgroup_count_x >>> 0), (workgroup_count_y >>> 0), (workgroup_count_z >>> 0));
		const fdg_gpu_compute_pass_encoder_end = (o) => o.end();
		const fdg_gpu_compute_pass_encoder_set_bind_group = (o, index, bind_group) => o.setBindGroup((index >>> 0), bind_group);
		const fdg_gpu_compute_pass_encoder_set_bind_group_dynamic_offsets_data = (o, index, bind_group, dynamic_offsets_data, dynamic_offsets_data_start, dynamic_offsets_data_length) => o.setBindGroup((index >>> 0), bind_group, dynamic_offsets_data, dynamic_offsets_data_start, (dynamic_offsets_data_length >>> 0));
		const fdg_gpu_device_features = o => o.features;
		const fdg_gpu_device_limits = o => o.limits;
		const fdg_gpu_device_queue = o => o.queue;
		const fdg_gpu_device_lost = o => o.lost;
		const fdg_gpu_device_set_onuncapturederror = (o, v) => { o.onuncapturederror = v; };
		const fdg_gpu_device_create_buffer = (o, descriptor) => o.createBuffer(descriptor);
		const fdg_gpu_device_create_texture = (o, descriptor) => o.createTexture(descriptor);
		const fdg_gpu_device_create_sampler_all = (o, descriptor) => o.createSampler(descriptor);
		const fdg_gpu_device_create_bind_group_layout = (o, descriptor) => o.createBindGroupLayout(descriptor);
		const fdg_gpu_device_create_pipeline_layout = (o, descriptor) => o.createPipelineLayout(descriptor);
		const fdg_gpu_device_create_bind_group = (o, descriptor) => o.createBindGroup(descriptor);
		const fdg_gpu_device_create_shader_module = (o, descriptor) => o.createShaderModule(descriptor);
		const fdg_gpu_device_create_compute_pipeline = (o, descriptor) => o.createComputePipeline(descriptor);
		const fdg_gpu_device_create_render_pipeline = (o, descriptor) => o.createRenderPipeline(descriptor);
		const fdg_gpu_device_create_command_encoder = (o) => o.createCommandEncoder();
		const fdg_gpu_device_create_query_set = (o, descriptor) => o.createQuerySet(descriptor);
		const fdg_gpu_queue_submit = (o, command_buffers) => o.submit(command_buffers);
		const fdg_gpu_queue_on_submitted_work_done = (o) => o.onSubmittedWorkDone();
		const fdg_gpu_queue_write_buffer = (o, buffer, buffer_offset, data) => o.writeBuffer(buffer, buffer_offset, data);
		const fdg_gpu_queue_write_buffer_object = fdg_gpu_queue_write_buffer;
		const fdg_gpu_queue_write_texture = (o, destination, data, data_layout, size) => o.writeTexture(destination, data, data_layout, size);
		const fdg_gpu_queue_write_texture_object = fdg_gpu_queue_write_texture;
		const fdg_gpu_render_pass_encoder_set_viewport = (o, x, y, width, height, min_depth, max_depth) => o.setViewport(x, y, width, height, min_depth, max_depth);
		const fdg_gpu_render_pass_encoder_set_scissor_rect = (o, x, y, width, height) => o.setScissorRect((x >>> 0), (y >>> 0), (width >>> 0), (height >>> 0));
		const fdg_gpu_render_pass_encoder_end = (o) => o.end();
		const fdg_gpu_render_pass_encoder_set_bind_group = (o, index, bind_group) => o.setBindGroup((index >>> 0), bind_group);
		const fdg_gpu_render_pass_encoder_set_bind_group_dynamic_offsets_data = (o, index, bind_group, dynamic_offsets_data, dynamic_offsets_data_start, dynamic_offsets_data_length) => o.setBindGroup((index >>> 0), bind_group, dynamic_offsets_data, dynamic_offsets_data_start, (dynamic_offsets_data_length >>> 0));
		const fdg_gpu_render_pass_encoder_set_pipeline = (o, pipeline) => o.setPipeline(pipeline);
		const fdg_gpu_render_pass_encoder_set_index_buffer = (o, buffer, index_format) => o.setIndexBuffer(buffer, index_format);
		const fdg_gpu_render_pass_encoder_set_index_buffer_all = (o, buffer, index_format, offset, size) => o.setIndexBuffer(buffer, index_format, offset, size);
		const fdg_gpu_render_pass_encoder_set_vertex_buffer = (o, slot, buffer) => o.setVertexBuffer((slot >>> 0), buffer);
		const fdg_gpu_render_pass_encoder_set_vertex_buffer_all = (o, slot, buffer, offset, size) => o.setVertexBuffer((slot >>> 0), buffer, offset, size);
		const fdg_gpu_render_pass_encoder_draw = (o, vertex_count) => o.draw((vertex_count >>> 0));
		const fdg_gpu_render_pass_encoder_draw_all = (o, vertex_count, instance_count, first_vertex, first_instance) => o.draw((vertex_count >>> 0), (instance_count >>> 0), (first_vertex >>> 0), (first_instance >>> 0));
		const fdg_gpu_render_pass_encoder_draw_indexed = (o, index_count) => o.drawIndexed((index_count >>> 0));
		const fdg_gpu_render_pass_encoder_draw_indexed_all = (o, index_count, instance_count, first_index, base_vertex, first_instance) => o.drawIndexed((index_count >>> 0), (instance_count >>> 0), (first_index >>> 0), base_vertex, (first_instance >>> 0));
		const fdg_gpu_render_pass_encoder_draw_indexed_indirect = (o, indirect_buffer, indirect_offset) => o.drawIndexedIndirect(indirect_buffer, indirect_offset);
		const fdg_gpu_render_pipeline_get_bind_group_layout = (o, index) => o.getBindGroupLayout((index >>> 0));
		const fdg_gpu_texture_create_view = (o) => o.createView();
		const fdg_gpu_texture_create_view_all = (o, descriptor) => o.createView(descriptor);
		const fdg_gpu_texture_destroy = (o) => o.destroy();
		const fdg_gpu_uncaptured_error_event_error = o => o.error;
		return { fdg_gpu_gpu, fdg_gpu_preferred_format, fdg_gpu_bind_group_entry, fdg_gpu_buffer_binding, fdg_gpu_buffer_descriptor, fdg_gpu_pipeline_layout_descriptor, fdg_gpu_query_set_descriptor, fdg_gpu_shader_module_descriptor, fdg_gpu_gpu_request_adapter_all, fdg_gpu_adapter_features, fdg_gpu_adapter_limits, fdg_gpu_adapter_info, fdg_gpu_adapter_request_device_all, fdg_gpu_adapter_info_vendor, fdg_gpu_adapter_info_architecture, fdg_gpu_adapter_info_description, fdg_gpu_buffer_map_async, fdg_gpu_buffer_get_mapped_range, fdg_gpu_buffer_unmap, fdg_gpu_buffer_destroy, fdg_gpu_canvas_context_configure, fdg_gpu_canvas_context_get_current_texture, fdg_gpu_command_encoder_begin_render_pass, fdg_gpu_command_encoder_begin_compute_pass, fdg_gpu_command_encoder_begin_compute_pass_all, fdg_gpu_command_encoder_copy_buffer_to_buffer_source_offset_all, fdg_gpu_command_encoder_copy_texture_to_buffer, fdg_gpu_command_encoder_resolve_query_set, fdg_gpu_command_encoder_finish, fdg_gpu_compute_pass_encoder_set_pipeline, fdg_gpu_compute_pass_encoder_dispatch_workgroups_all, fdg_gpu_compute_pass_encoder_end, fdg_gpu_compute_pass_encoder_set_bind_group, fdg_gpu_compute_pass_encoder_set_bind_group_dynamic_offsets_data, fdg_gpu_device_features, fdg_gpu_device_limits, fdg_gpu_device_queue, fdg_gpu_device_lost, fdg_gpu_device_set_onuncapturederror, fdg_gpu_device_create_buffer, fdg_gpu_device_create_texture, fdg_gpu_device_create_sampler_all, fdg_gpu_device_create_bind_group_layout, fdg_gpu_device_create_pipeline_layout, fdg_gpu_device_create_bind_group, fdg_gpu_device_create_shader_module, fdg_gpu_device_create_compute_pipeline, fdg_gpu_device_create_render_pipeline, fdg_gpu_device_create_command_encoder, fdg_gpu_device_create_query_set, fdg_gpu_queue_submit, fdg_gpu_queue_on_submitted_work_done, fdg_gpu_queue_write_buffer_object, fdg_gpu_queue_write_texture_object, fdg_gpu_render_pass_encoder_set_viewport, fdg_gpu_render_pass_encoder_set_scissor_rect, fdg_gpu_render_pass_encoder_end, fdg_gpu_render_pass_encoder_set_bind_group, fdg_gpu_render_pass_encoder_set_bind_group_dynamic_offsets_data, fdg_gpu_render_pass_encoder_set_pipeline, fdg_gpu_render_pass_encoder_set_index_buffer, fdg_gpu_render_pass_encoder_set_index_buffer_all, fdg_gpu_render_pass_encoder_set_vertex_buffer, fdg_gpu_render_pass_encoder_set_vertex_buffer_all, fdg_gpu_render_pass_encoder_draw, fdg_gpu_render_pass_encoder_draw_all, fdg_gpu_render_pass_encoder_draw_indexed, fdg_gpu_render_pass_encoder_draw_indexed_all, fdg_gpu_render_pass_encoder_draw_indexed_indirect, fdg_gpu_render_pipeline_get_bind_group_layout, fdg_gpu_texture_create_view, fdg_gpu_texture_create_view_all, fdg_gpu_texture_destroy, fdg_gpu_uncaptured_error_event_error };
	})();
	return {
		release: p => H.release(p),
		keep: p => H.put(H.get(p)),
		memory: (p, n) => H.put(new Uint8Array(memory.buffer, p >>> 0, n)),
		fdg_js_global(a0, n0) { const r = j0.fdg_js_global(F.text(a0, n0)); return H.put(r); },
		fdg_js_get(a0, a1, n1) { const r = j0.fdg_js_get(H.get(a0), F.text(a1, n1)); return H.put(r); },
		fdg_js_get_num(a0, a1, n1) { const r = j0.fdg_js_get_num(H.get(a0), F.text(a1, n1)); return +r; },
		fdg_js_get_str(a0, a1, n1) { const r = j0.fdg_js_get_str(H.get(a0), F.text(a1, n1)); return F.in("str", r); },
		fdg_js_get_bool(a0, a1, n1) { const r = j0.fdg_js_get_bool(H.get(a0), F.text(a1, n1)); return r ? 1 : 0; },
		fdg_js_set(a0, a1, n1, a2) { j0.fdg_js_set(H.get(a0), F.text(a1, n1), H.get(a2)); },
		fdg_js_set_num(a0, a1, n1, a2) { j0.fdg_js_set_num(H.get(a0), F.text(a1, n1), a2); },
		fdg_js_set_str(a0, a1, n1, a2, n2) { j0.fdg_js_set_str(H.get(a0), F.text(a1, n1), F.text(a2, n2)); },
		fdg_js_call(a0, a1, n1, a2, n2) { const r = j0.fdg_js_call(H.get(a0), F.text(a1, n1), F.view("ptr", a2, n2)); return H.put(r); },
		fdg_js_new(a0, a1, n1) { const r = j0.fdg_js_new(H.get(a0), F.view("ptr", a1, n1)); return H.put(r); },
		fdg_js_apply(a0, a1, n1) { const r = j0.fdg_js_apply(H.get(a0), F.view("ptr", a1, n1)); return H.put(r); },
		fdg_js_str(a0, n0) { const r = j0.fdg_js_str(F.text(a0, n0)); return H.put(r); },
		fdg_js_to_str(a0) { const r = j0.fdg_js_to_str(H.get(a0)); return F.in("str", r); },
		fdg_js_to_bool(a0) { const r = j0.fdg_js_to_bool(H.get(a0)); return r ? 1 : 0; },
		fdg_js_typeof(a0) { const r = j0.fdg_js_typeof(H.get(a0)); return F.in("str", r); },
		fdg_js_length(a0) { const r = j0.fdg_js_length(H.get(a0)); return r | 0; },
		fdg_js_at(a0, a1) { const r = j0.fdg_js_at(H.get(a0), a1); return H.put(r); },
		fdg_js_object() { const r = j0.fdg_js_object(); return H.put(r); },
		fdg_js_list(a0, n0) { const r = j0.fdg_js_list(F.view("ptr", a0, n0)); return H.put(r); },
		fdg_js_parse(a0, n0) { const r = j0.fdg_js_parse(F.text(a0, n0)); return H.put(r); },
		fdg_js_callback(a0) { const r = j0.fdg_js_callback(F.fn(a0, ["ptr"], "void")); return H.put(r); },
		fdg_js_then(a0, a1, a2) { j0.fdg_js_then(H.get(a0), F.fn(a1, ["ptr"], "void"), F.fn(a2, ["ptr"], "void")); },
		fdg_gpu_gpu() { const r = j1.fdg_gpu_gpu(); return H.put(r); },
		fdg_gpu_preferred_format() { const r = j1.fdg_gpu_preferred_format(); return F.in("str", r); },
		fdg_gpu_bind_group_entry(a0, a1) { const r = j1.fdg_gpu_bind_group_entry(a0, H.get(a1)); return H.put(r); },
		fdg_gpu_buffer_binding(a0) { const r = j1.fdg_gpu_buffer_binding(H.get(a0)); return H.put(r); },
		fdg_gpu_buffer_descriptor(a0, a1) { const r = j1.fdg_gpu_buffer_descriptor(Number(a0), a1); return H.put(r); },
		fdg_gpu_pipeline_layout_descriptor(a0, n0) { const r = j1.fdg_gpu_pipeline_layout_descriptor(F.view("ptr", a0, n0)); return H.put(r); },
		fdg_gpu_query_set_descriptor(a0, n0, a1) { const r = j1.fdg_gpu_query_set_descriptor(F.text(a0, n0), a1); return H.put(r); },
		fdg_gpu_shader_module_descriptor(a0, n0) { const r = j1.fdg_gpu_shader_module_descriptor(F.text(a0, n0)); return H.put(r); },
		fdg_gpu_gpu_request_adapter_all(a0, a1) { const r = j1.fdg_gpu_gpu_request_adapter_all(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_adapter_features(a0) { const r = j1.fdg_gpu_adapter_features(H.get(a0)); return H.put(r); },
		fdg_gpu_adapter_limits(a0) { const r = j1.fdg_gpu_adapter_limits(H.get(a0)); return H.put(r); },
		fdg_gpu_adapter_info(a0) { const r = j1.fdg_gpu_adapter_info(H.get(a0)); return H.put(r); },
		fdg_gpu_adapter_request_device_all(a0, a1) { const r = j1.fdg_gpu_adapter_request_device_all(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_adapter_info_vendor(a0) { const r = j1.fdg_gpu_adapter_info_vendor(H.get(a0)); return F.in("str", r); },
		fdg_gpu_adapter_info_architecture(a0) { const r = j1.fdg_gpu_adapter_info_architecture(H.get(a0)); return F.in("str", r); },
		fdg_gpu_adapter_info_description(a0) { const r = j1.fdg_gpu_adapter_info_description(H.get(a0)); return F.in("str", r); },
		fdg_gpu_buffer_map_async(a0, a1) { const r = j1.fdg_gpu_buffer_map_async(H.get(a0), a1); return H.put(r); },
		fdg_gpu_buffer_get_mapped_range(a0) { const r = j1.fdg_gpu_buffer_get_mapped_range(H.get(a0)); return H.put(r); },
		fdg_gpu_buffer_unmap(a0) { j1.fdg_gpu_buffer_unmap(H.get(a0)); },
		fdg_gpu_buffer_destroy(a0) { j1.fdg_gpu_buffer_destroy(H.get(a0)); },
		fdg_gpu_canvas_context_configure(a0, a1) { j1.fdg_gpu_canvas_context_configure(H.get(a0), H.get(a1)); },
		fdg_gpu_canvas_context_get_current_texture(a0) { const r = j1.fdg_gpu_canvas_context_get_current_texture(H.get(a0)); return H.put(r); },
		fdg_gpu_command_encoder_begin_render_pass(a0, a1) { const r = j1.fdg_gpu_command_encoder_begin_render_pass(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_command_encoder_begin_compute_pass(a0) { const r = j1.fdg_gpu_command_encoder_begin_compute_pass(H.get(a0)); return H.put(r); },
		fdg_gpu_command_encoder_begin_compute_pass_all(a0, a1) { const r = j1.fdg_gpu_command_encoder_begin_compute_pass_all(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_command_encoder_copy_buffer_to_buffer_source_offset_all(a0, a1, a2, a3, a4, a5) { j1.fdg_gpu_command_encoder_copy_buffer_to_buffer_source_offset_all(H.get(a0), H.get(a1), Number(a2), H.get(a3), Number(a4), Number(a5)); },
		fdg_gpu_command_encoder_copy_texture_to_buffer(a0, a1, a2, a3) { j1.fdg_gpu_command_encoder_copy_texture_to_buffer(H.get(a0), H.get(a1), H.get(a2), H.get(a3)); },
		fdg_gpu_command_encoder_resolve_query_set(a0, a1, a2, a3, a4, a5) { j1.fdg_gpu_command_encoder_resolve_query_set(H.get(a0), H.get(a1), a2, a3, H.get(a4), Number(a5)); },
		fdg_gpu_command_encoder_finish(a0) { const r = j1.fdg_gpu_command_encoder_finish(H.get(a0)); return H.put(r); },
		fdg_gpu_compute_pass_encoder_set_pipeline(a0, a1) { j1.fdg_gpu_compute_pass_encoder_set_pipeline(H.get(a0), H.get(a1)); },
		fdg_gpu_compute_pass_encoder_dispatch_workgroups_all(a0, a1, a2, a3) { j1.fdg_gpu_compute_pass_encoder_dispatch_workgroups_all(H.get(a0), a1, a2, a3); },
		fdg_gpu_compute_pass_encoder_end(a0) { j1.fdg_gpu_compute_pass_encoder_end(H.get(a0)); },
		fdg_gpu_compute_pass_encoder_set_bind_group(a0, a1, a2) { j1.fdg_gpu_compute_pass_encoder_set_bind_group(H.get(a0), a1, H.get(a2)); },
		fdg_gpu_compute_pass_encoder_set_bind_group_dynamic_offsets_data(a0, a1, a2, a3, n3, a4, a5) { j1.fdg_gpu_compute_pass_encoder_set_bind_group_dynamic_offsets_data(H.get(a0), a1, H.get(a2), F.view("u32", a3, n3), Number(a4), a5); },
		fdg_gpu_device_features(a0) { const r = j1.fdg_gpu_device_features(H.get(a0)); return H.put(r); },
		fdg_gpu_device_limits(a0) { const r = j1.fdg_gpu_device_limits(H.get(a0)); return H.put(r); },
		fdg_gpu_device_queue(a0) { const r = j1.fdg_gpu_device_queue(H.get(a0)); return H.put(r); },
		fdg_gpu_device_lost(a0) { const r = j1.fdg_gpu_device_lost(H.get(a0)); return H.put(r); },
		fdg_gpu_device_set_onuncapturederror(a0, a1) { j1.fdg_gpu_device_set_onuncapturederror(H.get(a0), H.get(a1)); },
		fdg_gpu_device_create_buffer(a0, a1) { const r = j1.fdg_gpu_device_create_buffer(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_device_create_texture(a0, a1) { const r = j1.fdg_gpu_device_create_texture(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_device_create_sampler_all(a0, a1) { const r = j1.fdg_gpu_device_create_sampler_all(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_device_create_bind_group_layout(a0, a1) { const r = j1.fdg_gpu_device_create_bind_group_layout(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_device_create_pipeline_layout(a0, a1) { const r = j1.fdg_gpu_device_create_pipeline_layout(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_device_create_bind_group(a0, a1) { const r = j1.fdg_gpu_device_create_bind_group(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_device_create_shader_module(a0, a1) { const r = j1.fdg_gpu_device_create_shader_module(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_device_create_compute_pipeline(a0, a1) { const r = j1.fdg_gpu_device_create_compute_pipeline(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_device_create_render_pipeline(a0, a1) { const r = j1.fdg_gpu_device_create_render_pipeline(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_device_create_command_encoder(a0) { const r = j1.fdg_gpu_device_create_command_encoder(H.get(a0)); return H.put(r); },
		fdg_gpu_device_create_query_set(a0, a1) { const r = j1.fdg_gpu_device_create_query_set(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_queue_submit(a0, a1, n1) { j1.fdg_gpu_queue_submit(H.get(a0), F.view("ptr", a1, n1)); },
		fdg_gpu_queue_on_submitted_work_done(a0) { const r = j1.fdg_gpu_queue_on_submitted_work_done(H.get(a0)); return H.put(r); },
		fdg_gpu_queue_write_buffer_object(a0, a1, a2, a3) { j1.fdg_gpu_queue_write_buffer_object(H.get(a0), H.get(a1), Number(a2), H.get(a3)); },
		fdg_gpu_queue_write_texture_object(a0, a1, a2, a3, a4) { j1.fdg_gpu_queue_write_texture_object(H.get(a0), H.get(a1), H.get(a2), H.get(a3), H.get(a4)); },
		fdg_gpu_render_pass_encoder_set_viewport(a0, a1, a2, a3, a4, a5, a6) { j1.fdg_gpu_render_pass_encoder_set_viewport(H.get(a0), a1, a2, a3, a4, a5, a6); },
		fdg_gpu_render_pass_encoder_set_scissor_rect(a0, a1, a2, a3, a4) { j1.fdg_gpu_render_pass_encoder_set_scissor_rect(H.get(a0), a1, a2, a3, a4); },
		fdg_gpu_render_pass_encoder_end(a0) { j1.fdg_gpu_render_pass_encoder_end(H.get(a0)); },
		fdg_gpu_render_pass_encoder_set_bind_group(a0, a1, a2) { j1.fdg_gpu_render_pass_encoder_set_bind_group(H.get(a0), a1, H.get(a2)); },
		fdg_gpu_render_pass_encoder_set_bind_group_dynamic_offsets_data(a0, a1, a2, a3, n3, a4, a5) { j1.fdg_gpu_render_pass_encoder_set_bind_group_dynamic_offsets_data(H.get(a0), a1, H.get(a2), F.view("u32", a3, n3), Number(a4), a5); },
		fdg_gpu_render_pass_encoder_set_pipeline(a0, a1) { j1.fdg_gpu_render_pass_encoder_set_pipeline(H.get(a0), H.get(a1)); },
		fdg_gpu_render_pass_encoder_set_index_buffer(a0, a1, a2, n2) { j1.fdg_gpu_render_pass_encoder_set_index_buffer(H.get(a0), H.get(a1), F.text(a2, n2)); },
		fdg_gpu_render_pass_encoder_set_index_buffer_all(a0, a1, a2, n2, a3, a4) { j1.fdg_gpu_render_pass_encoder_set_index_buffer_all(H.get(a0), H.get(a1), F.text(a2, n2), Number(a3), Number(a4)); },
		fdg_gpu_render_pass_encoder_set_vertex_buffer(a0, a1, a2) { j1.fdg_gpu_render_pass_encoder_set_vertex_buffer(H.get(a0), a1, H.get(a2)); },
		fdg_gpu_render_pass_encoder_set_vertex_buffer_all(a0, a1, a2, a3, a4) { j1.fdg_gpu_render_pass_encoder_set_vertex_buffer_all(H.get(a0), a1, H.get(a2), Number(a3), Number(a4)); },
		fdg_gpu_render_pass_encoder_draw(a0, a1) { j1.fdg_gpu_render_pass_encoder_draw(H.get(a0), a1); },
		fdg_gpu_render_pass_encoder_draw_all(a0, a1, a2, a3, a4) { j1.fdg_gpu_render_pass_encoder_draw_all(H.get(a0), a1, a2, a3, a4); },
		fdg_gpu_render_pass_encoder_draw_indexed(a0, a1) { j1.fdg_gpu_render_pass_encoder_draw_indexed(H.get(a0), a1); },
		fdg_gpu_render_pass_encoder_draw_indexed_all(a0, a1, a2, a3, a4, a5) { j1.fdg_gpu_render_pass_encoder_draw_indexed_all(H.get(a0), a1, a2, a3, a4, a5); },
		fdg_gpu_render_pass_encoder_draw_indexed_indirect(a0, a1, a2) { j1.fdg_gpu_render_pass_encoder_draw_indexed_indirect(H.get(a0), H.get(a1), Number(a2)); },
		fdg_gpu_render_pipeline_get_bind_group_layout(a0, a1) { const r = j1.fdg_gpu_render_pipeline_get_bind_group_layout(H.get(a0), a1); return H.put(r); },
		fdg_gpu_texture_create_view(a0) { const r = j1.fdg_gpu_texture_create_view(H.get(a0)); return H.put(r); },
		fdg_gpu_texture_create_view_all(a0, a1) { const r = j1.fdg_gpu_texture_create_view_all(H.get(a0), H.get(a1)); return H.put(r); },
		fdg_gpu_texture_destroy(a0) { j1.fdg_gpu_texture_destroy(H.get(a0)); },
		fdg_gpu_uncaptured_error_event_error(a0) { const r = j1.fdg_gpu_uncaptured_error_event_error(H.get(a0)); return H.put(r); },
	};
}
