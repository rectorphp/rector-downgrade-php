<?php

namespace Rector\Tests\Issues\DowngradeReadonlyNewInInitializer\Fixture;

class ReadonlyPromoted
{
    public function __construct(
        private readonly Logger $logger = new NullLogger(),
    ) {
    }
}

?>
-----
<?php

namespace Rector\Tests\Issues\DowngradeReadonlyNewInInitializer\Fixture;

class ReadonlyPromoted
{
    public function __construct(
        /**
         * @readonly
         */
        private ?Logger $logger = null
    )
    {
        $this->logger = $logger ?? new NullLogger();
    }
}

?>
