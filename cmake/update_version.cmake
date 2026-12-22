string(TIMESTAMP PROJECT_BUILD_TIME "%Y.%m.%d %H:%M:%S UTC" UTC)

set(PROJECT_GIT_BRANCH "unknown")
set(PROJECT_GIT_COMMIT "unknown")

execute_process(
  COMMAND git rev-parse --abbrev-ref HEAD
  WORKING_DIRECTORY ${SOURCE_DIR}
  OUTPUT_VARIABLE _branch
  OUTPUT_STRIP_TRAILING_WHITESPACE
  ERROR_QUIET
  RESULT_VARIABLE _result
)

if(_result EQUAL 0 AND _branch)
  set(PROJECT_GIT_BRANCH "${_branch}")
endif()

execute_process(
  COMMAND git rev-parse --short HEAD
  WORKING_DIRECTORY ${SOURCE_DIR}
  OUTPUT_VARIABLE _commit
  OUTPUT_STRIP_TRAILING_WHITESPACE
  ERROR_QUIET
  RESULT_VARIABLE _result
)

if(_result EQUAL 0 AND _commit)
  set(PROJECT_GIT_COMMIT "${_commit}")
endif()

configure_file(
  ${SOURCE_DIR}/src/version.h.in
  ${BINARY_DIR}/generated/version.h
  @ONLY
)
