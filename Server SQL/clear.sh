databases=`cat .databases`
echo -e 'Cleaning .sql files:'

for database in $databases; do
    if [ -f "$database.sql" ]; then
        echo "  -> Cleaning $database file..."
        rm "$database.sql"
    fi
done
