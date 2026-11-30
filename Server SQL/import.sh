databases=`cat .databases`
echo -e 'Import databases:'

for database in $databases; do
    if [ -f "$database.sql" ]; then
        echo "  -> Importing $database database..."
        mysql -u root $database < "$database.sql"
    fi
done
