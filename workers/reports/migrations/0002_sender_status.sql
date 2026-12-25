-- Lets a sender see what became of their own report. Only adds columns that may be empty, so
-- older rows and an older worker keep working.
ALTER TABLE reports ADD COLUMN status_key_hash TEXT; -- SHA-256 of the key only the sender's browser has
ALTER TABLE reports ADD COLUMN public_answer   TEXT; -- looking | needs-answer | fixed; NULL follows status
ALTER TABLE reports ADD COLUMN fixed_in        TEXT; -- Studio version, only with public_answer = 'fixed'
ALTER TABLE reports ADD COLUMN questions       TEXT; -- JSON ["model"], only with public_answer = 'needs-answer'
