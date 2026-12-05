using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace ServerStudy.Migrations
{
    /// <inheritdoc />
    public partial class NormalizeRankingColumnNames : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.RenameColumn(
                name: "UserID",
                table: "GameResults",
                newName: "UserId");

            migrationBuilder.RenameColumn(
                name: "Killscore",
                table: "GameResults",
                newName: "KillScore");

            migrationBuilder.RenameColumn(
                name: "Deathscore",
                table: "GameResults",
                newName: "DeathScore");
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.RenameColumn(
                name: "UserId",
                table: "GameResults",
                newName: "UserID");

            migrationBuilder.RenameColumn(
                name: "KillScore",
                table: "GameResults",
                newName: "Killscore");

            migrationBuilder.RenameColumn(
                name: "DeathScore",
                table: "GameResults",
                newName: "Deathscore");
        }
    }
}
