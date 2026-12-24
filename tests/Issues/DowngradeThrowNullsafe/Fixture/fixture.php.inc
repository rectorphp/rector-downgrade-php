<?php

namespace Rector\Tests\Issues\DowngradeThrowNullsafe\Fixture;

class Fixture
{
    public function run($s)
    {
        $s = \Transliterator::create('Any-Latin; Latin-ASCII')?->transliterate($s)
	    	?? throw new Nette\InvalidStateException('Transliterator::transliterate() failed.');
    }
}

?>
-----
<?php

namespace Rector\Tests\Issues\DowngradeThrowNullsafe\Fixture;

class Fixture
{
    public function run($s)
    {
        $s = ($nullsafeVariable1 = \Transliterator::create('Any-Latin; Latin-ASCII')) ? $nullsafeVariable1->transliterate($s) : null;
        if ($s === null) {
            throw new Nette\InvalidStateException('Transliterator::transliterate() failed.');
        }
    }
}

?>
