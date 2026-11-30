package ca.carleton.musicapp.controller;

import org.junit.jupiter.api.Test;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.test.context.SpringBootTest;
import org.springframework.boot.webmvc.test.autoconfigure.AutoConfigureMockMvc;
import org.springframework.http.MediaType;
import org.springframework.test.web.servlet.MockMvc;

import java.util.UUID;

import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

/** Full application context: upload a session, then read progress back over HTTP. */
@SpringBootTest
@AutoConfigureMockMvc
class ProgressControllerIT {

    @Autowired
    private MockMvc mvc;

    @Test
    void uploadedResultsShowUpInProgress() throws Exception {
        // A made-up instrument keeps this test independent of other tests' data.
        String instrument = "theremin-" + UUID.randomUUID();
        mvc.perform(post("/api/sessions").contentType(MediaType.APPLICATION_JSON)
                        .content(sessionJson(instrument)))
                .andExpect(status().isCreated());

        mvc.perform(get("/api/progress/notes").param("instrument", instrument))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.length()").value(2))
                // weakest first: E2 was never played correctly
                .andExpect(jsonPath("$[0].note").value("E2"))
                .andExpect(jsonPath("$[0].accuracy").value(0.0))
                .andExpect(jsonPath("$[0].unrecognized").value(1))
                .andExpect(jsonPath("$[1].note").value("A4"))
                .andExpect(jsonPath("$[1].accuracy").value(1.0))
                .andExpect(jsonPath("$[1].averageAbsCentsOffset").value(3.1));
    }

    @Test
    void unknownInstrumentHasNoProgress() throws Exception {
        mvc.perform(get("/api/progress/notes").param("instrument", "kazoo-" + UUID.randomUUID()))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.length()").value(0));
    }

    private static String sessionJson(String instrument) {
        return """
                {
                  "clientSessionId": "%s",
                  "instrument": "%s",
                  "tuning": "standard",
                  "startedAt": "2026-10-28T15:00:00Z",
                  "endedAt": "2026-10-28T15:05:00Z",
                  "results": [
                    {"requestedNote": "A4", "detectedNote": "A4", "detectedFrequencyHz": 440.8,
                     "centsOffset": 3.1, "outcome": "CORRECT", "attempts": 1, "durationMs": 2100},
                    {"requestedNote": "E2", "outcome": "UNRECOGNIZED", "attempts": 3, "durationMs": 6400}
                  ]
                }
                """.formatted(UUID.randomUUID(), instrument);
    }
}
