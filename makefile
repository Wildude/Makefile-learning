TEST_DIR := tests
SDL_OBJ    := $(SDL_DIR)/obj
BAS_OBJ    := $(BAS_DIR)/obj
CORE_OBJ   := $(SDL_OBJ) $(BAS_OBJ)
TEST_OBJ   := $(TEST_DIR)/obj

BIN_DIR := bin

# Vendor DLLs
DLLS_DIR := DLLS
DLLS := $(wildcard $(DLLS_DIR)/*.dll)

# ===============================
# Create directories
# ===============================
.PHONY: dirs
dirs:
	@for %d in ($(CORE_OBJ)) do if not exist "%d" mkdir "%d"
	@if not exist "$(TEST_OBJ)" mkdir "$(TEST_OBJ)"
	@if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"

# ===============================
# Copy DLLs into BIN_DIR
# ===============================
.PHONY: copy_dlls
copy_dlls: dirs
	@for %f in ($(DLLS)) do copy /Y "%f" "$(BIN_DIR)" >nul
