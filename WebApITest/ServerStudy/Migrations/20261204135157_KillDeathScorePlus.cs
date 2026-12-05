using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace ServerStudy.Migrations
{
    /// <inheritdoc />
    public partial class KillDeathScorePlus : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropColumn(
                name: "UserEmail",
                table: "GameResults");

            migrationBuilder.RenameColumn(
                name: "score",
                table: "GameResults",
                newName: "Killscore");

            migrationBuilder.AddColumn<int>(
                name: "Deathscore",
                table: "GameResults",
                type: "int",
                nullable: false,
                defaultValue: 0);
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropColumn(
                name: "Deathscore",
                table: "GameResults");

            migrationBuilder.RenameColumn(
                name: "Killscore",
                table: "GameResults",
                newName: "score");

            migrationBuilder.AddColumn<string>(
                name: "UserEmail",
                table: "GameResults",
                type: "nvarchar(max)",
                nullable: false,
                defaultValue: "");
        }
    }
}
