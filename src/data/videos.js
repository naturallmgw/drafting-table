// Every YouTube video the lessons show. Each one was found on YouTube and checked through
// YouTube's oEmbed endpoint (which only answers for videos that exist and may be embedded).
// Lessons show them with <Video id="..." />. The lessons themselves are written separately;
// the videos are extra viewing by other teachers, credited to their channels.
// id: { title, channel, handle, length (as YouTube showed it, or ''), checked }
export const VIDEOS = {
  SgSFYJF_vNQ: { title: 'Creating a Project in Unreal Engine', channel: 'Unreal Engine', handle: '@UnrealEngine', length: '6:27', checked: '2026-12-23' },
  e83pKSlfGR0: { title: 'Unreal Engine 5 Beginner Tutorial 2026 - UE5 Starter Course', channel: 'Unreal Sensei', handle: '@UnrealSensei', length: '5:50:19', checked: '2026-12-23' },
};
