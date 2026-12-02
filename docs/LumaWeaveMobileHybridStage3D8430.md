# Stage 3D.8.4.30

Commits 8b5dbef75574f13e8cb460bca35c67caab1fcbdd and 222c32e79ef593b5294fd8e9d5c047885d584051 extend validated CPU descriptor packets and persistent uploads with expected identity and revision arrays. Valid pages derive expected values after independent revision and ownership callbacks; invalid pages have zero expected values. Logical descriptor budget is 52 bytes per page plus 32 bytes per level per snapshot. Existing double uploader owns all four buffers. Actual atlas coordination, signed retention and dispatch call-site integration pending. No builds/tests or main merge.
