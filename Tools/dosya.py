import os

def list_files_and_folders(start_path, output_file="file_structure.txt"):
    with open(output_file, "w", encoding="utf-8") as file:
        for root, dirs, files in os.walk(start_path):
            level = root.replace(start_path, "").count(os.sep)
            indent = " " * 4 * level
            file.write(f"{indent}{os.path.basename(root)}/\n")
            print(f"{indent}{os.path.basename(root)}/")
            sub_indent = " " * 4 * (level + 1)
            for f in files:
                file.write(f"{sub_indent}{f}\n")
                print(f"{sub_indent}{f}")

    print(f"\nDosya yapısı '{output_file}' dosyasına yazıldı.")

# Kullanımı:
# Burada start_path'i dosyaların bulunduğu ana klasörle değiştirin.
list_files_and_folders("C:\\Users\\Raviel\\Desktop\\M2_Project")
