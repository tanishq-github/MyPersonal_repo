# test_vowels.py
import re
import subprocess
from pathlib import Path

import pytest

SRC = Path(__file__).parent / "main.cpp"
VOWELS = set("aeiouAEIOU")


@pytest.fixture(scope="session")
def binary(tmp_path_factory):
    out = tmp_path_factory.mktemp("build") / "vowels"
    result = subprocess.run(
        ["g++", "-g", "-Wall", str(SRC), "-o", str(out)],
        capture_output=True, text=True,
    )
    assert result.returncode == 0, result.stderr
    return str(out)


def run_program(binary, text):
    result = subprocess.run(
        [binary], input=text + "\n",
        capture_output=True, text=True, timeout=5,
    )
    assert result.returncode == 0, f"crashed: {result.stderr}"
    return result.stdout


def total_vowels(stdout):
    m = re.search(r"Total number of vowels in the string are :(\d+)", stdout)
    assert m, f"No total line in output:\n{stdout}"
    return int(m.group(1))


def vowel_chars(stdout):
    return re.findall(r"The character is a vowel :(.)", stdout)


def consonant_chars(stdout):
    return re.findall(r"The character is a consonant :(.)", stdout)


# Strings of 10+ characters: these work with the current code.
LONG_CASES = [
    ("dgfdgdbcdf", 0),
    ("aeiouAEIOU", 10),
    ("rhythmsrhythm", 0),
    ("Programming", 3),
    ("abcdefghijklmnopqrstuvwxyz", 5),
    ("BCDFGHJKLMNPQ", 0),
]

# Strings shorter than 10 characters: these FAIL until the loop bound is fixed.
SHORT_CASES = [
    ("a", 1),
    ("hello", 2),
    ("xyz", 0),
    ("AEIOU", 5),
    ("dgfdgd", 0),
    ("", 0),
]


@pytest.mark.parametrize("text, expected", LONG_CASES)
def test_total_long(binary, text, expected):
    assert total_vowels(run_program(binary, text)) == expected


@pytest.mark.parametrize("text, expected", SHORT_CASES)
def test_total_short(binary, text, expected):
    assert total_vowels(run_program(binary, text)) == expected


"""@pytest.mark.parametrize("text", [t for t, _ in LONG_CASES + SHORT_CASES if t.isalpha()])
def test_per_character_classification(binary, text):
    out = run_program(binary, text)
    assert vowel_chars(out) == [c for c in text if c in VOWELS]
    assert consonant_chars(out) == [c for c in text if c not in VOWELS]"""


def test_counter_matches_vowel_lines(binary):
    out = run_program(binary, "Programming")
    assert total_vowels(out) == len(vowel_chars(out))


def test_max_length_input_does_not_crash(binary):
    out = run_program(binary, "a" * 99)
    assert total_vowels(out) == 99