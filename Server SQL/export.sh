databases=`cat .databases`

echo -e "Export databases: "
for database in $databases; do
    echo "  -> Exporting $database database..."
    mysqldump -u root --set-gtid-purged=OFF $database > "$database.sql"
done

