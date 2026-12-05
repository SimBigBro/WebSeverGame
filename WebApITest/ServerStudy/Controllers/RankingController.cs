using Microsoft.AspNetCore.Http;
using Microsoft.AspNetCore.Mvc;
using ServerStudy.Data;
using ServerStudy.Models;

namespace ServerStudy.Controllers
{
    [Route("api/[controller]")]
    [ApiController]
    public class RankingController : ControllerBase
    {
        ApplicationDbContext db;

        public RankingController(ApplicationDbContext context)
        {
            db = context;
        }


        [HttpGet]
        public List<GameResult> GetGameLists()
        {
            List<GameResult> results = db.GameResults.OrderByDescending(item => item.KillScore).ToList();

            return results;
        }

        //[HttpPost("{id}")]
        //public GameResult GetGameResult(int id)
        //{
        //    GameResult gameResult = db.GameResults.Where(item => item.Id == id).FirstOrDefault();

        //    return gameResult;
        //}
        [HttpPost]
        public async Task<IActionResult> AddGameResult([FromBody] GameResult player)
        {
             if (player.UserId <= 0 || string.IsNullOrWhiteSpace(player.UserName)
                || player.KillScore < 0 || player.DeathScore < 0)
            {
                return BadRequest("플레이어 ID, 이름, 점수를 확인하세요.");
            }

            var result = new GameResult
            {
                UserId = player.UserId,
                UserName = player.UserName,
                KillScore = player.KillScore,
                DeathScore = player.DeathScore,
                Date = DateTime.UtcNow
            };

            db.GameResults.Add(result);
            await db.SaveChangesAsync();

            return Ok(true);
        }


    }
}
