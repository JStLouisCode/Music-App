package ca.carleton.musicapp.controller;

import ca.carleton.musicapp.dto.NoteProgressResponse;
import ca.carleton.musicapp.service.ProgressService;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * Read-only progress figures for the app's progress screen. Only handles HTTP concerns;
 * the logic lives in {@link ProgressService}.
 */
@RestController
@RequestMapping("/api/progress")
public class ProgressController {

    private final ProgressService service;

    public ProgressController(ProgressService service) {
        this.service = service;
    }

    /** e.g. GET /api/progress/notes or GET /api/progress/notes?instrument=guitar */
    @GetMapping("/notes")
    public List<NoteProgressResponse> notes(@RequestParam(required = false) String instrument) {
        return service.perNote(instrument);
    }
}
