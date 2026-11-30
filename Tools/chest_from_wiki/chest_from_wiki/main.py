from bs4 import BeautifulSoup, ResultSet
from bs4.element import Tag
import urllib.request
from urllib.parse import quote
import re

SOURCE_URL: str = "https://fr-wiki.metin2.gameforge.com/index.php/Coffre_des_gardes_du_dr."
ITEM_NAMES_FILE: str = "item_names.txt"
OUTPUT_DIR: str = "output.txt"


def get_html_from_url(url: str) -> str:
	"""get HTML from the website page with the URL"""
	encoded_url = quote(url, safe=':/?=&')
	fp = urllib.request.urlopen(encoded_url)
	bytes_html = fp.read()
	fp.close()
	return bytes_html.decode("utf8")


def load_html(html: str) -> BeautifulSoup:
	"""load the HTML into a BeautifulSoup object"""
	return BeautifulSoup(html, 'html.parser')


def get_filtered_divs(divs: list[Tag]) -> list[Tag]:
	"""get the filtered divs from the divs"""
	return [div for div in divs if len(div.find_all('a')) == 2]


def get_filtered_names(divs: list[Tag]) -> list[str]:
	"""Get the filtered names from the divs and return them as a list of strings"""
	# Remove first <a> (with class 'image')
	for div in divs:
		image_link = div.find('a', class_='image')
		if image_link:
			image_link.decompose()

	# Unwrap the second <a>
	for div in divs:
		second_link = div.find('a')
		if second_link:
			second_link.unwrap()

	# Return a list of the text content of each div
	return [div.get_text(strip=True) for div in divs]


def read_item_names_from_file(file: str) -> dict[str, int]:
	"""Read the item names from the file and return them as a dictionary"""
	item_dict = {}
	with open(file, "r", encoding="utf-8") as names:
		for line in names.readlines()[1:]:
			vnum, name = line.split('\t')
			item_dict[name.strip()] = int(vnum)
	return item_dict


def split_name_with_count(s: str) -> tuple[str, int] | None:
	"""Split the name with the count at the end"""
	match = re.search(r'^(.*)x(\d+)$', s)
	if match:
		return match.group(1), int(match.group(2))
	return None


def split_name_for_yang(s: str) -> tuple[str, int] | None:
	"""Split the name for yangs"""
	if "yang" in s.lower():
		return 'Yang', int(''.join(re.findall(r'\d', s)))


def remove_parentheses_content(s: str) -> str:
	"""Remove the content between parentheses"""
	return re.sub(r'\(.*?\)', '', s).strip()


def get_name_with_vnum(item_dict: dict[str, int], vnum: int) -> str:
	"""Get the name of the item with the vnum"""
	for name, v in item_dict.items():
		if v == vnum:
			return name
	return "Item not found"


def find_item(item: str, item_dict: dict[str, int]) -> tuple[int, int]:
	"""Find the item in the item dictionary and return the vnum and the count"""
	# Simple case
	if item in item_dict:
		return item_dict[item], 1

	# Case with count at the end
	splited = split_name_with_count(item)
	if splited:
		name, count = splited
		if name in item_dict:
			return item_dict[name], count

	# Yangs case :
	splited = split_name_for_yang(item)
	if splited:
		name, count = splited
		return item_dict[name], count

	# Try to add +0 at the end
	if item + "+0" in item_dict:
		return item_dict[item + "+0"], 1
	if item + " +0" in item_dict:
		return item_dict[item + " +0"], 1
	# Remove parenthesis and try again
	if '(' in item:
		return find_item(remove_parentheses_content(item), item_dict)

	print("--> Item not found:", item)
	return 0, 0


def render(item_dict: dict[str, int], final_items_names: list[str]) -> None:
	"""Render the final items names"""
	with open(OUTPUT_DIR, "w", encoding="utf8") as output_file:
		output_file.write("Group\tXXXX\n")
		output_file.write("{\n")
		output_file.write("\tVnum\t[VNUM COFFRE] -- Nom coffre\n")
		for i, item in enumerate(final_items_names):
			vnum, count = find_item(item, item_dict)
			if vnum == 0 and count == 0:
				output_file.write(f"--> Item not found: {item}\n")
			output_file.write(f"\t{i}\t{vnum}\t{count}\t100 -- {get_name_with_vnum(item_dict, vnum)}\n")
		output_file.write("}")


def main():
	# Load HTML from the source URL
	html: str = get_html_from_url(SOURCE_URL)
	# Parse the HTML
	soup: BeautifulSoup = load_html(html)
	# Get divs from the table
	divs: ResultSet = soup.find('table').find_all("div")
	# Filter the divs to keep only those that have 2 links
	filtered_divs: list[Tag] = get_filtered_divs(divs)
	# Get the names from the filtered divs
	final_items_names: list[str] = get_filtered_names(filtered_divs)
	# Read the item names from the file
	item_dict: dict[str, int] = read_item_names_from_file(ITEM_NAMES_FILE)

	# Render the final items names
	render(item_dict, final_items_names)


if __name__ == "__main__":
	main()
