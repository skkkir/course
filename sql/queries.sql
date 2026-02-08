-- name: check_user_exists
SELECT COUNT(*) FROM users WHERE full_name = $1;

-- name: register_user
INSERT INTO users (full_name, password_hash, salt) VALUES ($1, $2, $3) RETURNING id;

-- name: get_user_by_name
SELECT id, full_name, password_hash, salt FROM users WHERE full_name = $1;

-- name: get_user_by_id
SELECT id, full_name, created_at FROM users WHERE id = $1;

-- name: create_session
INSERT INTO sessions (user_id, session_token, expires_at) VALUES ($1, $2, $3) RETURNING id;

-- name: validate_session
SELECT s.id, s.user_id, u.full_name FROM sessions s JOIN users u ON s.user_id = u.id WHERE s.session_token = $1 AND s.expires_at > CURRENT_TIMESTAMP;

-- name: delete_session
DELETE FROM sessions WHERE session_token = $1;

-- name: delete_expired_sessions
DELETE FROM sessions WHERE expires_at < CURRENT_TIMESTAMP;

-- name: delete_user_sessions
DELETE FROM sessions WHERE user_id = $1;

-- name: create_task
INSERT INTO tasks (user_id, title, description, priority, status, deadline) VALUES ($1, $2, $3, $4, $5, $6) RETURNING id;

-- name: get_tasks_by_user
SELECT id, title, description, priority, status, deadline, created_at FROM tasks WHERE user_id = $1 ORDER BY deadline ASC NULLS LAST;

-- name: get_task_by_id
SELECT id, user_id, title, description, priority, status, deadline, created_at FROM tasks WHERE id = $1 AND user_id = $2;

-- name: update_task
UPDATE tasks SET title = $3, description = $4, priority = $5, status = $6, deadline = $7 WHERE id = $1 AND user_id = $2;

-- name: delete_task
DELETE FROM tasks WHERE id = $1 AND user_id = $2;

-- name: get_pending_tasks_count
SELECT COUNT(*) FROM tasks WHERE user_id = $1 AND status = 'pending';

-- name: get_completed_tasks_count
SELECT COUNT(*) FROM tasks WHERE user_id = $1 AND status = 'completed';

-- name: create_meeting
INSERT INTO meetings (user_id, title, description, start_time, end_time, location) VALUES ($1, $2, $3, $4, $5, $6) RETURNING id;

-- name: get_meetings_by_user
SELECT id, title, description, start_time, end_time, location, created_at FROM meetings WHERE user_id = $1 ORDER BY start_time ASC;

-- name: get_meeting_by_id
SELECT id, user_id, title, description, start_time, end_time, location, created_at FROM meetings WHERE id = $1 AND user_id = $2;

-- name: update_meeting
UPDATE meetings SET title = $3, description = $4, start_time = $5, end_time = $6, location = $7 WHERE id = $1 AND user_id = $2;

-- name: delete_meeting
DELETE FROM meetings WHERE id = $1 AND user_id = $2;

-- name: get_upcoming_meetings_count
SELECT COUNT(*) FROM meetings WHERE user_id = $1 AND start_time > CURRENT_TIMESTAMP;

-- name: create_note
INSERT INTO notes (user_id, title, content) VALUES ($1, $2, $3) RETURNING id;

-- name: get_notes_by_user
SELECT id, title, content, created_at FROM notes WHERE user_id = $1 ORDER BY created_at DESC;

-- name: get_note_by_id
SELECT id, user_id, title, content, created_at FROM notes WHERE id = $1 AND user_id = $2;

-- name: update_note
UPDATE notes SET title = $3, content = $4 WHERE id = $1 AND user_id = $2;

-- name: delete_note
DELETE FROM notes WHERE id = $1 AND user_id = $2;

-- name: get_notes_count
SELECT COUNT(*) FROM notes WHERE user_id = $1;

-- name: create_report
INSERT INTO reports (user_id, report_type, report_data) VALUES ($1, $2, $3) RETURNING id;

-- name: get_reports_by_user
SELECT id, report_type, report_data, created_at FROM reports WHERE user_id = $1 ORDER BY created_at DESC;

-- name: get_report_by_id
SELECT id, user_id, report_type, report_data, created_at FROM reports WHERE id = $1 AND user_id = $2;

-- name: delete_report
DELETE FROM reports WHERE id = $1 AND user_id = $2;

-- name: get_weekly_stats
SELECT 
    (SELECT COUNT(*) FROM tasks WHERE user_id = $1 AND created_at >= CURRENT_DATE - INTERVAL '7 days') as tasks_created,
    (SELECT COUNT(*) FROM tasks WHERE user_id = $1 AND status = 'completed' AND created_at >= CURRENT_DATE - INTERVAL '7 days') as tasks_completed,
    (SELECT COUNT(*) FROM meetings WHERE user_id = $1 AND start_time >= CURRENT_DATE - INTERVAL '7 days') as meetings_held,
    (SELECT COUNT(*) FROM notes WHERE user_id = $1 AND created_at >= CURRENT_DATE - INTERVAL '7 days') as notes_created;
