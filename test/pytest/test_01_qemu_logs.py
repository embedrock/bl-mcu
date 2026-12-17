import pytest

@pytest.mark.qemu_only
def test_bootloader_started_successful(board):
    match = board.wait_for_regex_in_file(r"Bootloader v")
    assert match is not None, "waited 'Bootloader v'"

@pytest.mark.qemu_only
def test_bootloader_jump_application(board):
    match = board.wait_for_regex_in_file(r"Jumping to the first image")
    assert match is not None, "Jumping to the first image"

@pytest.mark.qemu_only
def test_main_application_started(board):
    match = board.wait_for_regex_in_file(r"-==Application started==-")
    assert match is not None, "-==Application started==-"




