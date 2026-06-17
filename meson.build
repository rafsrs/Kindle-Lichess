project('kindlelichess', 'cpp', version: '0.1.0', meson_version: '>=1.1', default_options: ['cpp_std=c++17', 'warning_level=3', 'werror=true'])

core_sources = files(
  'src/chess/chess_game.cpp',
  'src/lichess/uci_normalizer.cpp',
  'src/lichess/endpoint_policy.cpp',
  'src/lichess/stream_reconciler.cpp',
  'src/net/ndjson_decoder.cpp',
  'src/net/proxy_config.cpp',
  'src/auth/pkce.cpp',
  'src/auth/token_redactor.cpp',
  'src/clock/game_clock.cpp',
  'src/app/state_machine.cpp',
  'src/persistence/settings_store.cpp',
)

core_inc = include_directories('src')
core_lib = static_library('kindlelichess_core', core_sources, include_directories: core_inc)
core_dep = declare_dependency(link_with: core_lib, include_directories: core_inc)

executable('kindlelichess-cli', files('src/main.cpp'), dependencies: core_dep, install: true)

gtk_dep = dependency('gtk+-2.0', required: get_option('gui'))
if gtk_dep.found()
  executable('kindlelichess-gtk', files('src/ui/gtk_app.cpp'), dependencies: [core_dep, gtk_dep], install: true)
endif

test_exe = executable('kindlelichess_tests', files(
  'tests/unit/test_main.cpp',
  'tests/unit/test_chess.cpp',
  'tests/unit/test_lichess.cpp',
  'tests/unit/test_ndjson.cpp',
  'tests/unit/test_auth.cpp',
  'tests/unit/test_app.cpp',
), dependencies: core_dep)

test('unit', test_exe)

test('fairplay_scan', find_program('python3'), args: [meson.project_source_root() / 'scripts/fairplay_scan.py', meson.project_source_root()])
test('package_layout_scan', find_program('python3'), args: [meson.project_source_root() / 'scripts/verify_package_layout.py', meson.project_source_root()])
test('piece_asset_scan', find_program('python3'), args: [meson.project_source_root() / 'scripts/verify_piece_assets.py', meson.project_source_root()])
test('preflight_index_scan', find_program('python3'), args: [meson.project_source_root() / 'scripts/verify_preflight_index.py', meson.project_source_root()])
