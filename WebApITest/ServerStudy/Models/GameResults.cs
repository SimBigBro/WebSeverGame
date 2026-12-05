namespace ServerStudy.Models
{
    public class GameResult
    {
        public int Id { get; set;}
        public int UserId {get; set;}
        public string UserName {get; set; }
        //public string UserEmail {get; set; }
        public int KillScore {get; set; }
        public int DeathScore {get; set; }
        public DateTime Date {get; set; }


    }
}
